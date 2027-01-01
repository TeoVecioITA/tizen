/* tests/seven: the new cards, in every language that has their words and right to left: what the remote does on each, and
   that their words stay inside. Given a folder, it writes them there */
#include "svg.h"
#include "words.h"
#include "core/kidstime.h"
#include "core/stremio.h"
#include "core/yearlog.h"
#include <math.h>
#include <time.h>
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { if (++fails < 40) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } } while (0)
static int lg; const char *T(const char *k) { for (int i = 0; i < NKEYS; i++) if (!strcmp(KEYS[i], k)) return WORDS[lg][i]; CHECK(0, "no words for %s", k); return k; }
const char *T1(const char *en, const char *k, const char *v) { static char b[4][300]; static int q; q = (q + 1) & 3; char f[40]; snprintf(f, sizeof f, "{%s}", k); const char *t = T(en), *p = strstr(t, f); if (!p) { CHECK(0, "%s", t); return t; } snprintf(b[q], 300, "%.*s%s%s", (int)(p - t), t, v, p + strlen(f)); return b[q]; }
void gfx_shadow(float x, float y, float w, float h, float r, float b, uint32_t c) { (void)x; (void)y; (void)w; (void)h; (void)r; (void)b; (void)c; }
void gfx_rrect_v(float x, float y, float w, float h, float r, uint32_t a, uint32_t b) { static int id; id++; out("<linearGradient id=\"v%d\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"%s\"/>", id, "#000"); out("<stop offset=\"1\" stop-color=\"#000\"/></linearGradient>"); (void)b; gfx_rrect(x, y, w, h, r, col_alpha(a, 0.3f)); }
int text_wrap_count(const char *s, float mw, int max, int px, int wt, float tr) { int n = (int)ceilf(text_width(s, px, wt, tr) / mw * 1.06f); return n < 1 ? 1 : n > max ? max : n; }
static int cut; int text_draw_wrapped(const char *s, float x, float y, float mw, int max, int px, int wt, uint32_t c, float tr, int al, float lh) { int n = text_wrap_count(s, mw, max, px, wt, tr); if (text_width(s, px, wt, tr) > mw * max) cut++; if (al == ALIGN_START) al = rtlOn ? ALIGN_RIGHT : ALIGN_LEFT; const char *p = s;
  for (int i = 0; i < n; i++) { char b[400]; size_t k = 0, sp = 0; while (p[k] && k < 390) { b[k] = p[k]; b[k + 1] = 0; if (p[k] == ' ') sp = k; if (cw_of(b, px, wt) > mw && sp) { k = sp; break; } k++; } if (i == n - 1) { snprintf(b, sizeof b, "%s", p); k = strlen(p); } else b[k] = 0; text_draw(b, x, y + i * lh, px, wt, c, 0, mw, al); p += k; while (*p == ' ') p++; } return n; }
static char said[200]; void toast(const char *m, int ms, const char *k) { (void)ms; (void)k; snprintf(said, sizeof said, "%s", m); } int app_mirror_key(int k) { return !rtlOn ? k : k == K_LEFT ? K_RIGHT : k == K_RIGHT ? K_LEFT : k; }
void sb_fmt_runtime(int m, char *o, size_t c) { if (m / 60) snprintf(o, c, m % 60 ? "%dh %dmin" : "%dh", m / 60, m % 60); else snprintf(o, c, "%dmin", m); }
/* the account */
static int locked = 1, given; static char lockOf[20]; static void (*then_)(void); const char *profiles_active(void) { return "p2"; } int profiles_locked(const char *id) { (void)id; return locked; } void whos_lock_then(const char *id, void (*f)(void)) { snprintf(lockOf, sizeof lockOf, "%s", id); then_ = f; } void kidstime_more(const char *id, time_t t, int m) { (void)t; given += !strcmp(id, "p2") ? m : 0; }
static int have[2]; static YearSum YS; int yearlog_sum(int y, YearSum *o) { time_t t = time(NULL); struct tm m; localtime_r(&t, &m); int i = m.tm_year + 1900 - y; if (i < 0 || i > 1 || !have[i]) { memset(o, 0, sizeof *o); o->year = y; return 0; } *o = YS; o->year = y; return 1; }
#define GAP BGAP
#define pick bpick
#define Q BQ
#include "ui/btnrow.c"
#undef Q
#undef GAP
#undef pick
#define key kkey
#include "ui/osk.c"
#undef key
#undef GAP
#include "phone.h"
#include "screens/findcard.c"
#undef PAD
#define key lkey
#define tick ltick
#define draw ldraw
#define close_ lclose
#include "screens/limitcard.c"
#undef key
#undef tick
#undef draw
#undef close_
#define key ykey
#define tick ytick
#define draw ydraw
#define close_ yclose
#include "screens/yearcard.c"
#undef key
#undef tick
#undef draw
#undef close_
#undef PAD
static const char *dir; static char path_[400]; static const char *path(const char *n) { snprintf(path_, sizeof path_, "%s/seven-%s-%s%s.svg", dir ? dir : "", n, LG[lg], rtlOn ? "-rtl" : ""); return dir ? path_ : NULL; }
static void inside(const char *what, float x0, float x1, float y0, float y1) { int nt = 0; CHECK(!noff && !ncl, "%s: what it pushed", what); CHECK(!cut, "%s %s: words cut", what, LG[lg]); cut = 0; for (int i = 0; i < nbox; i++) if (box[i].what == 't') { nt++; CHECK(box[i].x >= x0 - 1 && box[i].x + box[i].w <= x1 + 1 && box[i].y >= y0 && box[i].y + box[i].h <= y1, "%s %s%s: words out (%.0f+%.0f, %.0f+%.0f)", what, LG[lg], rtlOn ? " rtl" : "", box[i].x, box[i].w, box[i].y, box[i].h); } CHECK(nt > 1, "%s: nothing written", what); }
static void fshow(const char *n) { for (int i = 0; i < 60; i++) findcard_tick(1 / 60.0f); svg_open(path(n)); findcard_draw(); svg_close(); inside(n, 90, 1830, 130, 950); }
static void type(const char *s) { for (; *s; s++) { int i = *s >= 'a' && *s <= 'z' ? *s - 'a' : -1, r = i < 0 ? 4 : i / 10, c = i < 0 ? 1 : i % 10; while (F.k.r < r) findcard_key(K_DOWN); while (F.k.r > r) findcard_key(K_UP); while (F.k.c < c) findcard_key(K_RIGHT); while (F.k.c > c) findcard_key(K_LEFT); findcard_key(K_OK); } }
static void t_find(void) {
  int to = rtlOn ? K_LEFT : K_RIGHT, from = rtlOn ? K_RIGHT : K_LEFT; Cue c[9]; char tx[9][120]; for (int i = 0; i < 9; i++) { snprintf(tx[i], 120, i == 2 ? "Dove sono finiti tutti quanti, e perch\xc3\xa9 nessuno me lo ha detto prima che arrivassimo fin qui?" : "Dove sono i soldi numero %d?", i); c[i] = (Cue){ 100 + i * 700, 102 + i * 700, tx[i] }; }
  findcard_open(); CHECK(findcard_on() && findcard_what() == FINDT_WAIT, "open"); fshow("find-wait"); nudged = 0; while (F.k.c != (rtlOn ? 0 : 9)) findcard_key(to); findcard_key(to); CHECK(!F.side && nudged == 1, "nothing to go to yet"); findcard_text(c, 4, FINDT_PART); type("dove"); CHECK(!strcmp(F.q, "dove") && F.n == 4, "typed: %s, %d", F.q, F.n); fshow("find-part");
  findcard_text(c, 9, FINDT_ALL); CHECK(F.n == 9 && !strcmp(F.q, "dove"), "the fuller text: the same words"); while (F.k.c != (rtlOn ? 0 : 9) && !F.side) findcard_key(to); findcard_key(to); CHECK(F.side && findcard_at() == 100, "across"); for (int i = 0; i < 6; i++) findcard_key(K_DOWN); CHECK(F.sel == 6 && F.top == 2, "down the list"); fshow("find"); CHECK(findcard_key(K_OK) == FINDCARD_GO && findcard_at() == 100 + 6 * 700, "there: %.0f", findcard_at());
  findcard_text(c + 1, 8, FINDT_ALL); CHECK(F.side && findcard_at() == 100 + 6 * 700 && F.sel == 5, "still on the same line"); for (int i = 0; i < 6; i++) findcard_key(K_UP); CHECK(!F.sel && !F.top, "up"); findcard_key(from); CHECK(!F.side, "back to the letters"); CHECK(findcard_ptr(F.rx + 40, F.ry + RH * 1.5f, 1) == FINDCARD_GO && F.sel == 1, "the pointer"); CHECK(findcard_ptr(4, 4, 1) == FINDCARD_NONE, "beside it"); findcard_key(K_BACK); CHECK(!F.side && findcard_on(), "Back: the letters");
  nowT += 1; findcard_tick(0.01f); phone_types("soldi numero 7"); nowT += 1; findcard_tick(0.01f); CHECK(!strcmp(F.q, "soldi numero 7") && F.n == 1 && phonePlain > 0, "from the phone: %s, %d", F.q, F.n); fshow("find-phone"); phone_types("https://example.com/x"); nowT += 1; findcard_tick(0.01f); CHECK(!strcmp(F.q, "soldi numero 7"), "a link is not words"); phone_types("dove"); nowT += 1; findcard_tick(0.01f); CHECK(!strcmp(F.q, "dove") && F.n == 8, "typed again: %d", F.n);
  type("zz"); CHECK(!F.n, "nobody"); fshow("find-none"); for (int i = 0; i < 6; i++) CHECK(findcard_key(K_BACK) == FINDCARD_NONE, "Back deletes"); CHECK(!F.q[0] && findcard_key(K_BACK) == FINDCARD_CLOSE, "then closes"); findcard_text(NULL, 0, FINDT_NO); fshow("find-no"); CHECK(findcard_key(K_PLAYPAUSE) == FINDCARD_CLOSE, "play"); findcard_close(); for (int i = 0; i < 60; i++) findcard_tick(1 / 60.0f); nbox = 0; findcard_draw(); CHECK(!nbox && findcard_key(K_OK) == FINDCARD_NONE, "gone"); }
static void t_limit(void) {
  int to = K_LEFT; given = 0; locked = 1; then_ = NULL; limitcard_open(90); CHECK(app_overlay == &limitScreen, "over the page"); CHECK(L.b.sel == LB_OK && L.b.red[LB_MORE] && !L.b.red[LB_OK] && !strcmp(L.b.ic[0], "pf_lock"), "more time first and red, all right in focus"); for (int i = 0; i < 40; i++) limitScreen.tick(1 / 60.0f); svg_open(path("limit")); limitScreen.draw(); svg_close(); inside("limit", 300, 1620, 120, 960); CHECK(rtlOn ? L.b.x[LB_MORE] > L.b.x[LB_OK] : L.b.x[LB_MORE] < L.b.x[LB_OK], "more time where reading starts"); limitScreen.key(to); limitScreen.key(K_OK); CHECK(!app_overlay && then_ && !strcmp(lockOf, "main") && !given, "the code first"); then_(); CHECK(given == 30, "then half an hour");
  locked = 0; then_ = NULL; limitcard_open(30); limitScreen.key(to); said[0] = 0; limitScreen.key(K_OK); CHECK(!then_ && given == 30 && said[0], "no lock: no more time"); limitcard_open(30); limitScreen.key(K_OK); CHECK(!app_overlay, "all right"); limitcard_open(30); limitScreen.key(K_BACK); CHECK(!app_overlay, "Back"); for (int i = 0; i < 40; i++) limitScreen.tick(1 / 60.0f); nbox = 0; limitScreen.draw(); CHECK(!nbox, "gone"); }
static void yshow(const char *n) { for (int i = 0; i < 60; i++) yearScreen.tick(1 / 60.0f); svg_open(path(n)); yearScreen.draw(); svg_close(); inside(n, 200, 1720, 110, 970); }
static void t_year(void) {
  have[0] = have[1] = 0; yearcard_open(); yshow("year-none"); nudged = 0; yearScreen.key(K_LEFT); CHECK(nudged == 1, "no year before"); yearScreen.key(K_BACK); CHECK(!app_overlay, "closed");
  memset(&YS, 0, sizeof YS); for (int i = 0; i < 12; i++) { YS.month[i] = (i * 7 % 12) * 5400; YS.secs += YS.month[i]; } YS.films = 128; YS.eps = 1046; YS.series = 12; YS.ng = 4; YS.na = 5; YS.nt = 3; static const char *const G[4] = { "Drama", "Comedy", "Animation", "Adventure" }; for (int i = 0; i < 4; i++) { snprintf(YS.g[i].name, 96, "%s", G[i]); YS.g[i].s = 90000 - i * 20000; } for (int i = 0; i < 5; i++) { snprintf(YS.a[i].name, 96, i == 1 ? "Un Nome Davvero Lunghissimo Che Non Finisce" : "Anna Bianchi"); YS.a[i].s = 50000 - i * 9000; } for (int i = 0; i < 3; i++) { snprintf(YS.t[i].name, 96, i ? "Il Signore degli Anelli: La Compagnia dell'Anello" : "La serie"); YS.t[i].s = 80000 - i * 30000; }
  struct tm m; memset(&m, 0, sizeof m); m.tm_year = 127; m.tm_mon = 2; m.tm_mday = 5; m.tm_hour = 12; YS.from = mktime(&m); have[0] = have[1] = 1; yearcard_open(); yshow("year"); int y = Y.year; yearScreen.key(K_LEFT); CHECK(Y.year == y - 1, "the year before"); yshow("year-before"); nudged = 0; yearScreen.key(K_LEFT); CHECK(Y.year == y - 1 && nudged == 1, "and no further"); yearScreen.key(K_RIGHT); CHECK(Y.year == y, "back to this one"); yearScreen.key(K_BACK); YS.secs = 1500; yearcard_open(); CHECK(Y.s.secs == 1500, "read again when opened"); yshow("year-little"); yearScreen.key(K_OK); CHECK(!app_overlay, "closed"); }
int main(int argc, char **argv) { dir = argc > 1 && argv[1][0] ? argv[1] : NULL; for (lg = 0; lg < NLG; lg++) for (rtlOn = 0; rtlOn < 2; rtlOn++) { const char *d = dir; if (strcmp(LG[lg], "it") || rtlOn) { if (!(rtlOn && !lg)) dir = NULL; } t_find(); t_limit(); t_year(); dir = d; } printf("%d checks, %d failed\n", checks, fails); return fails != 0; }
