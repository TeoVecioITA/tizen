/* The profiles' pictures (see facepic.h). A still one comes through the picture cache (ui/img.c) in two sizes, drawn scaled
   while a face grows or flies. A GIF's frames are made on a thread of their own, one ahead, into one texture; only while it
   shows and at a size its moving can be seen (the clock's small face stays still: Home asks nothing more of the TV). */
#include "platform/plat.h"
#include "ui/facepic.h"
#include "ui/gif.h"
#include "ui/gfx.h"
#include "ui/img.h"
#include "ui/resample.h"
#include "ui/widgets.h"
#include "core/app.h"
#include "core/net.h"
#include "core/store.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BIG 400
#define SMALL 160
#define ANIM_FROM 80.0f    /* moving from this size up */

/* ---- GIFs ---- */
#define NG 6
#define GS 240             /* a frame as shown: GS x GS */
enum { G_FREE, G_READ, G_ASK, G_NET, G_TAKE, G_ON, G_BAD }; /* read: from the disk (the thread); ask, net: from the network; take: the bytes just came (the thread keeps a copy); on; bad: not a moving one */
typedef struct { int st, busy, want, ready, ms; char url[PIC_URL]; FaceFrame f; unsigned char *data; size_t len; Gif *g; unsigned char *px; GLuint tex; double due, seen; unsigned gen; } Anim;
static Anim A[NG]; static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t cv = PTHREAD_COND_INITIALIZER; static int thOn; static unsigned genN;
static void gkey(const char *url, char *out, size_t cap) { snprintf(out, cap, "gif|%s", url); }
static unsigned char *frame_of(Gif *g, const FaceFrame *pf, int *ms) { /* the next one, cut to a square as the still one is, at the size it shows */
  int w, h; const unsigned char *f = gif_next(g, &w, &h, ms); if (!f) return NULL; float x, y, s; pf_box(pf, (float)w, (float)h, &x, &y, &s);
  return sb_resample_square(f, w, h, x, y, s, GS); }
static void *worker(void *arg) { (void)arg; plat_thread_background(5); pthread_mutex_lock(&mu);
  for (;;) { Anim *a = NULL; for (int i = 0; i < NG && !a; i++) if (!A[i].busy && (A[i].st == G_READ || A[i].st == G_TAKE || (A[i].st == G_ON && A[i].want && !A[i].ready))) a = &A[i];
    if (!a) { pthread_cond_wait(&cv, &mu); continue; }
    a->busy = 1; int st = a->st; char key[PIC_URL + 8]; gkey(a->url, key, sizeof key); Gif *g = a->g; unsigned char *data = a->data, *px = NULL; size_t len = a->len; FaceFrame pf = a->f; int ms = 0; pthread_mutex_unlock(&mu);
    if (st == G_READ) data = cache_read(key, 0, &len); else if (st == G_TAKE) cache_write(key, data, len);
    if (data && !g && pic_kind(data, len) == PIC_GIF) g = gif_open(data, len);
    if (g) px = frame_of(g, &pf, &ms);
    pthread_mutex_lock(&mu); a->busy = 0; a->data = data; a->len = len; a->g = g; a->want = 0;
    if (st == G_READ && !data) a->st = G_ASK; else if (!px || !gif_moves(g)) { free(px); a->st = G_BAD; } else { a->st = G_ON; a->px = px; a->ms = ms; a->ready = 1; } } /* (one frame only: the still picture is it) */
  return NULL; }
static void anim_free(Anim *a) { gif_close(a->g); free(a->data); free(a->px); if (a->tex) gfx_tex_free(a->tex); memset(a, 0, sizeof *a); } /* under mu, not busy */
typedef struct { unsigned gen; int i; } GAsk;
static void on_gif(int st, const unsigned char *body, size_t len, void *ud) { GAsk *q = ud; pthread_mutex_lock(&mu); Anim *a = &A[q->i];
  if (a->st == G_NET && a->gen == q->gen) { unsigned char *c = st == 200 && len && len <= PIC_BYTES ? malloc(len) : NULL; if (c) { memcpy(c, body, len); a->data = c; a->len = len; a->st = G_TAKE; pthread_cond_signal(&cv); } else { a->st = G_BAD; a->due = app_now() + 60; } }
  pthread_mutex_unlock(&mu); free(q); }
static GLuint gif_tex(const char *url, const FaceFrame *pf) { /* its frame now; 0: none yet */
  Anim *a = NULL, *fr = NULL; FaceFrame f = { 0, 0, 0 }; if (pf && pf->z > 0) f = *pf; pthread_mutex_lock(&mu);
  for (int i = 0; i < NG; i++) { if (A[i].st && !memcmp(&A[i].f, &f, sizeof f) && !strcmp(A[i].url, url)) a = &A[i]; else if (!A[i].st && !fr) fr = &A[i]; }
  if (!a && fr) { a = fr; memset(a, 0, sizeof *a); snprintf(a->url, sizeof a->url, "%s", url); a->f = f; a->st = G_READ; a->gen = ++genN;
    if (!thOn) { pthread_t t; if (!pthread_create(&t, NULL, worker, NULL)) { pthread_detach(t); thOn = 1; } else a->st = G_BAD; }
    pthread_cond_signal(&cv); }
  if (a) a->seen = app_now(); GLuint t = a && a->st == G_ON ? a->tex : 0; pthread_mutex_unlock(&mu); return t; }
void facepic_tick(void) { double now = app_now(); int wake = 0; pthread_mutex_lock(&mu);
  for (int i = 0; i < NG; i++) { Anim *a = &A[i]; if (!a->st || a->busy) continue;
    if (now - a->seen > 4 && a->st != G_NET) { anim_free(a); continue; } /* (no longer shown: its file and frame let go) */
    if (a->st == G_ASK) { GAsk *q = malloc(sizeof *q); if (q) { q->gen = a->gen; q->i = i; a->st = G_NET; net_get_max(a->url, PIC_BYTES, 40000, on_gif, q); } }
    else if (a->st == G_BAD && a->due > 0 && now > a->due) { a->due = 0; a->st = G_ASK; } /* (it did not come: again a minute later) */
    else if (a->st == G_ON && now - a->seen < 0.5) {
      if (a->ready && now >= a->due) { if (a->tex) gfx_tex_update(a->tex, a->px, 0, 0, GS, GS, 4); else a->tex = gfx_tex_create(a->px, GS, GS, 4, 1);
        free(a->px); a->px = NULL; a->ready = 0; a->due = (now - a->due < 0.2 ? a->due : now) + a->ms / 1000.0; }
      if (!a->ready && !a->want) { a->want = 1; wake = 1; } } }
  if (wake) pthread_cond_signal(&cv); pthread_mutex_unlock(&mu); }

/* ---- a face ---- */
static GLuint still(const char *u, const FaceFrame *f, int s) { return img_get_framed(u, s, f, 1, NULL); }
static int state(const char *u, const FaceFrame *f, int s) { int st; img_get_framed(u, s, f, 0, &st); return st; }
void facepic_draw(const char *pic, int anim, const FaceFrame *f, unsigned seed, int pal, float cx, float cy, float d, const FaceLife *l, float alpha) {
  if (!pic || !*pic) { face_draw(seed, pal, cx, cy, d, l, alpha); return; }
  if (alpha <= 0.001f || d < 1) return;
  int s = d > SMALL * 1.1f ? BIG : SMALL, o = s == BIG ? SMALL : BIG; float x = cx - d / 2, y = cy - d / 2;
  GLuint g = anim && d >= ANIM_FROM ? gif_tex(pic, f) : 0, t = g ? 0 : still(pic, f, s);
  if (!g && !t && state(pic, f, o) > 0) t = still(pic, f, o); /* (growing or flying: the other size until this one is in) */
  if (!g && !t && state(pic, f, s) < 0) { face_draw(seed, pal, cx, cy, d, l, alpha); return; } /* (it won't come: the drawn face) */
  gfx_opacity_push(alpha);
  if (g) { gfx_circle(cx, cy, d / 2 - 1, RGB(24, 22, 32)); gfx_image(g, x, y, d, d, d / 2, 0xffffffffu, 0, 0, 1, 1); } /* (dark behind a see-through one) */
  else { if (!t || gfx_tex_fade(t) < 1) ph_circle(cx, cy, d / 2 - 1); else gfx_circle(cx, cy, d / 2 - 1, RGB(24, 22, 32)); if (t) gfx_image(t, x, y, d, d, 0, 0xffffffffu, 0, 0, 1, 1); }
  gfx_opacity_pop(); }
void facepic_of(const Profile *p, float cx, float cy, float d, const FaceLife *l, float alpha) { facepic_draw(p->pic, p->anim, &p->fr, p->seed, p->pal, cx, cy, d, l, alpha); }
int facepic_ready(const char *pic, const FaceFrame *f) { return still(pic, f, BIG) != 0; }
int facepic_adjust(const char *pic, const FaceFrame *f, float cx, float cy, float d, float alpha, float *aspect) {
  float as = 0, x0, y0, side, b = d * 1.16f; /* (clear of the name under it) */ GLuint t = img_get(pic, 800, 800, &as); if (!t || as <= 0) return 0; if (aspect) *aspect = as;
  pf_box(f, as, 1, &x0, &y0, &side); float k = d / side;
  gfx_opacity_push(alpha); gfx_clip_push(cx - b / 2, cy - b / 2, b, b); gfx_rect(cx - b / 2, cy - b / 2, b, b, RGB(24, 22, 32));
  gfx_image(t, cx - d / 2 - x0 * k, cy - d / 2 - y0 * k, as * k, k, 0, 0xffffffffu, 0, 0, 1, 1);
  gfx_ring_out(cx - d / 2, cy - d / 2, d, d, d / 2, d * 0.45f, RGBA(12, 11, 17, 190)); /* (over the square's corners too) */
  gfx_ring(cx - d / 2, cy - d / 2, d, d, d / 2, 3, WHITE_A(230)); gfx_clip_pop(); gfx_opacity_pop(); return 1; }

/* ---- a link from the phone ---- */
typedef struct { char url[PIC_URL]; int page, gif; void (*cb)(int, const char *, void *); void *ud; } Check;
static void on_check(int st, const unsigned char *body, size_t len, void *ud) { Check *c = ud; int k = st >= 200 && st < 300 ? pic_kind(body, len) : st == 413 ? PIC_NONE : PIC_FAR; char u[PIC_URL];
  if (k == PIC_PAGE) { if (!c->page && pic_page_image((const char *)body, c->url, u, sizeof u)) { c->page = 1; snprintf(c->url, sizeof c->url, "%s", u); net_get_max(c->url, PIC_BYTES, 40000, on_check, c); return; } k = PIC_NONE; } /* (once: a page's picture is a picture) */
  if (k == PIC_WEBPS) { if (!c->gif && pic_as_gif(c->url, u, sizeof u)) { c->gif = 1; snprintf(c->url, sizeof c->url, "%s", u); net_get_max(c->url, PIC_BYTES, 40000, on_check, c); return; } k = PIC_NONE; }
  if (k == PIC_GIF) { char key[PIC_URL + 8]; gkey(c->url, key, sizeof key); cache_write(key, body, len); } /* (kept: it moves at once) */
  c->cb(k, c->url, c->ud); free(c); }
void facepic_check(const char *url, void (*cb)(int, const char *, void *), void *ud) {
  Check *c = pic_url_ok(url) ? calloc(1, sizeof *c) : NULL; if (!c) { cb(PIC_NONE, url, ud); return; }
  snprintf(c->url, sizeof c->url, "%s", url); c->cb = cb; c->ud = ud; net_get_max(url, PIC_BYTES, 40000, on_check, c); }
