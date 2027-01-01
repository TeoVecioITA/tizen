/* The marks offered once when a film or a season's last episode ends (core/taste.h): a small glass card low on the
   page the film returns to, the three marks as icons with their names; Left / Right along them, OK marks (the heart fills red and beats, a thumb nods its way, then the card goes), Back or a few
   seconds untouched and it goes. Never over a film, never twice for a title. */
#include "screens/tasteoffer.h"
#include "core/taste.h"
#include "core/app.h"
#include "core/keys.h"
#include "core/i18n.h"
#include "core/hit.h"
#include "ui/gfx.h"
#include "ui/glass.h"
#include "ui/text.h"
#include "ui/icon.h"
#include "ui/widgets.h"
#include "ui/sound.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static struct { int open, sel; Item it; Tween a; double lastKey; Screen *under; float w[3]; unsigned lg; int pick, told; double at; } O; /* pick: 1 + the mark taken, its motion from at */
static const int MK[3] = { TASTE_LOVE, TASTE_LIKE, TASTE_NO };
#define OH 132.0f
#define CIR 64.0f
#define FX 1.05 /* a mark's motion, seconds; then the card goes */
static void close_it(void) { if (!O.open) return; O.open = 0; if (O.pick && !O.told) { O.told = 1; toast(taste_mark_name(MK[O.pick - 1]), 1600, NULL); app_refresh_boards(); } /* (said, and the rows made again, once the motion is over) */ tween_to(&O.a, 0, 0.22f, EASE_IN_OUT); if (app_overlay) app_overlay = O.under; O.under = NULL; }
static void choose(int j) { if (j < 0 || j > 2 || O.pick || !O.open) return; sound_play(SND_TOGGLE); taste_set_mark(O.it.id, O.it.type, MK[j]); O.sel = j; O.pick = j + 1; O.at = app_now(); }
static int key(int k) {
  O.lastKey = app_now();
  if (O.pick && (k == K_LEFT || k == K_RIGHT || k == K_OK)) return 1;
  if (k == K_LEFT || k == K_RIGHT) { int d = app_mirror_key(k) == K_RIGHT ? 1 : -1; if (O.sel + d >= 0 && O.sel + d < 3) { O.sel += d; sound_focus(); } return 1; }
  if (k == K_OK) { choose(O.sel); return 1; }
  close_it(); return k == K_BACK ? 1 : 0; } /* (any other key: it goes, and the key goes on to the page) */
static void tick(float dt) { tween_tick(&O.a, dt); if (O.open && (O.pick ? app_now() - O.at > FX : app_now() - O.lastKey > 9)) close_it(); }
static float card_w(void) { if (O.lg != i18n_gen() || !O.w[0]) { O.lg = i18n_gen(); for (int j = 0; j < 3; j++) { float t = text_width(taste_mark_name(MK[j]), 24, 600, 0); O.w[j] = t > CIR ? t : CIR; } } return 48 + O.w[0] + O.w[1] + O.w[2] + 2 * 40 + 48; }
static void pick_focus(int j, int b) { (void)b; if (!O.pick) O.sel = j; O.lastKey = app_now(); }
static void pick_act(int j, int b) { (void)b; choose(j); }
static float span(float t, float from, float len) { t = (t - from) / len; return t < 0 ? 0 : t > 1 ? 1 : t; }
/* the mark just taken, t seconds ago. The heart: empty, filled red from its foot up, then one beat, a ring and sparks
   going out. A thumb: up it jumps, down it dips, tilting, and settles */
static void draw_taken(int j, float cx, float cy, float t) {
  uint32_t red = RGB(0xf2, 0x3b, 0x55); int love = MK[j] == TASTE_LOVE; float go = span(t, love ? 0.46f : 0.05f, 0.5f), out = 1 - (1 - go) * (1 - go);
  if (go > 0 && go < 1) { float r = CIR / 2 + 20 * out; gfx_ring(cx - r, cy - r, 2 * r, 2 * r, r, 3 * (1 - go), col_alpha(love ? red : ACC2, 0.8f * (1 - go)));
    if (love) for (int i = 0; i < 8; i++) { float an = (i + 0.5f) * (float)M_PI / 4, d = 24 + 24 * out; gfx_circle(cx + d * sinf(an), cy - d * cosf(an), 3.2f * (1 - go), red); } }
  if (love) { float f = span(t, 0.08f, 0.4f), b = span(t, 0.46f, 0.45f), sc = 1 + 0.5f * sinf(b * (float)M_PI) * (1 - b), k = span(t, 0, 0.15f); f = f * f * (3 - 2 * f);
    gfx_circle(cx, cy, CIR / 2, WHITE_A(30)); if (k < 1) lglass_accent(cx - CIR / 2, cy - CIR / 2, CIR, CIR, CIR / 2, 1 - k); /* (the highlight away: red shows on the dark) */
    if (f < 1) { icon_draw("tm_none", cx - 17, cy - 17, 34, WHITE_A(235)); if (f > 0) { float top = cy - 17 + 30.5f - 26.5f * f; gfx_clip_push(cx - 18, top, 36, cy + 18 - top); icon_draw("tm_love", cx - 17, cy - 17, 34, red); gfx_clip_pop(); } return; }
    gfx_scale_push(sc, sc, cx, cy); icon_draw("tm_love", cx - 17, cy - 17, 34, red); gfx_scale_pop(); return; }
  float u = span(t, 0, 0.75f), up = MK[j] == TASTE_LIKE ? -1 : 1, jump = sinf(span(t, 0, 0.42f) * (float)M_PI), sc = 1 + 0.16f * jump;
  lglass_accent(cx - CIR / 2, cy - CIR / 2, CIR, CIR, CIR / 2, 1); gfx_scale_push(sc, sc, cx, cy);
  icon_draw_rot(taste_mark_icon(MK[j]), cx - 17, cy - 17 + up * 9 * jump, 34, ACC_FG, up * 22 * sinf(u * 2 * (float)M_PI) * (1 - u)); gfx_scale_pop(); }
static void draw(void) {
  float a = O.a.v; if (a <= 0.003f) return; int rtl = app_rtl(); float W = card_w(), x0 = SB_W / 2 - W / 2, y0 = SB_H - 96 - OH + 18 * (1 - a);
  gfx_opacity_push(a); gfx_shadow(x0, y0 + 18, W, OH, 30, 60, BLACK_A(120)); gfx_rrect(x0, y0, W, OH, 30, RGBA(18, 16, 26, 232)); gfx_ring(x0, y0, W, OH, 30, 1, WHITE_A(22));
  float x = rtl ? x0 + W - 48 : x0 + 48;
  for (int j = 0; j < 3; j++) { float cw = O.w[j], cx = rtl ? x - cw / 2 : x + cw / 2, cy = y0 + 22 + CIR / 2; int f = j == O.sel; float t = O.pick ? (float)(app_now() - O.at) : 0, al = O.pick && !f ? 1 - 0.7f * span(t, 0, 0.2f) : 1; /* (the two left aside dim) */
    if (al < 1) gfx_opacity_push(al);
    if (O.pick && f) draw_taken(j, cx, cy, t);
    else { if (f) lglass_accent(cx - CIR / 2, cy - CIR / 2, CIR, CIR, CIR / 2, 1); else gfx_circle(cx, cy, CIR / 2, WHITE_A(30));
    icon_draw(taste_mark_icon(MK[j]), cx - 17, cy - 17, 34, f ? ACC_FG : WHITE_A(235)); }
    text_draw(taste_mark_name(MK[j]), cx, y0 + 22 + CIR + 8, 24, 600, f ? WHITE_A(255) : WHITE_A(190), 0, 0, ALIGN_CENTER); if (al < 1) gfx_opacity_pop();
    if (O.open) hit_add(cx - cw / 2, y0, cw, OH, pick_focus, pick_act, j, 0);
    x += (rtl ? -1 : 1) * (cw + 40); }
  gfx_opacity_pop(); }
static Screen offer = { NULL, NULL, key, tick, draw, NULL, NULL, NULL, NULL, NULL };
void tasteoffer_show(const Item *it) {
  if (!SB_TASTE_MARKS || !it || O.open) return; O.it = *it; O.open = 1; O.sel = O.pick = O.told = 0; O.lastKey = app_now(); if (app_overlay != &offer) O.under = app_overlay; app_overlay = &offer;
  tween_set(&O.a, 0); tween_to(&O.a, 1, 0.32f, EASE_CSS_EASEOUT); fprintf(stderr, "[taste] the marks offered\n"); }
int tasteoffer_open(void) { return O.open; }

/* development / test: SB_TASTE_FIT=1: Taste's words in every language against their places: the label line (For you,
   the moment's pill, the longest line), the moments' line of six, the card menu's mark names, the offer card; and
   nothing left in English */
#include "core/tastectx.h"
const char *taste_line_en(int m, int k);
const char *taste_mood_en(int m);
int taste_fit_check(const char *assetDir) {
  int bad = 0, n = i18n_lang_count();
  for (int i = 0; i < n; i++) { const char *lc = i18n_lang_code(i); i18n_init(assetDir, lc); int en = !strcmp(lc, "en");
    char lab[64]; snprintf(lab, sizeof lab, "%s", T("For you")); text_upper(lab, sizeof lab); float tw = text_width(lab, 25, 800, 5.0f), pill = 0, line = 0, chips = 0;
    for (int m = 0; m < TM_N; m++) { float w = 18 + 26 + 10 + text_width(taste_moment_name(m), 22, 700, 0) + 36; if (w > pill) pill = w; for (int k = 0; k < 3; k++) { const char *l = T(taste_line_en(m, k)); float lw = text_width(l, 23, 500, 0); if (lw > line) line = lw; if (!en && !strcmp(l, taste_line_en(m, k))) { bad++; fprintf(stderr, "[fit] %s: a line in English\n", lc); } } }
    { float ws[TMD_N]; int nm = 0; for (int m = TMD_FUNNY; m < TMD_MORE; m++) { const char *e = taste_mood_en(m); if (!en && !strcmp(taste_moment_name(m), e) && strcmp(lc, "en")) { bad++; fprintf(stderr, "[fit] %s: a mood in English (%s)\n", lc, e); } ws[nm++] = 26 + 26 + 10 + text_width(taste_moment_name(m), 24, 700, 0) + 26; }
      for (int a = 0; a < nm; a++) for (int b = a + 1; b < nm; b++) if (ws[b] > ws[a]) { float t = ws[a]; ws[a] = ws[b]; ws[b] = t; }
      chips = 26 + 26 + 10 + text_width(taste_moment_name(TMD_FORYOU), 24, 700, 0) + 26 + 26 + 26 + 10 + text_width(taste_moment_name(TMD_MORE), 24, 700, 0) + 26 + 2 * 12;
      for (int m = 0; m < TASTE_LINE_MOODS; m++) chips += ws[m] + 12; } /* (the line at its widest: For you, the five widest moods, More, as the shelf draws them) */
    float labelLine = 16 + tw + 22 + pill + 22 + (line < 760 ? line : 760), room = SB_W - 96;
    float mk = 0; const int MK3[3] = { TASTE_LOVE, TASTE_LIKE, TASTE_NO }; for (int j = 0; j < 3; j++) { float w = text_width(taste_mark_name(MK3[j]), 27, 600, 0); if (w > mk) mk = w; if (!en && !strcmp(taste_mark_name(MK3[j]), j == 0 ? "Love" : j == 1 ? "Like" : "Not for me")) { bad++; fprintf(stderr, "[fit] %s: a mark in English\n", lc); } }
    O.lg = 0; float offer = card_w();
    if (getenv("SB_TASTE_FIT_ALL")) fprintf(stderr, "[fit] %s: label line %.0f, longest line %.0f, chips %.0f of %.0f; mark names %.0f of 360; offer %.0f\n", lc, labelLine, line, chips, room, mk, offer);
    if (line > 760 || labelLine > room || chips > room || mk > 360 || offer > room) { bad++; fprintf(stderr, "[fit] %s: label line %.0f (line %.0f of 760), chips %.0f of %.0f, mark names %.0f of 360, offer %.0f\n", lc, labelLine, line, chips, room, mk, offer); } }
  fprintf(stderr, "[fit] Taste: %d of %d languages do not fit\n", bad, n); return bad; }
