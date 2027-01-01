/* tests/eight: the cards of the new functions, in every language that has their words and right to left: what the remote
   does on each, and that their words stay inside. Given a folder, it writes them there */
#include "svg.h"
#include "words.h"
#include "core/stremio.h"
#include <math.h>
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { if (++fails < 40) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } } while (0)
static int lg; const char *T(const char *k) { for (int i = 0; i < NKEYS; i++) if (!strcmp(KEYS[i], k)) return WORDS[lg][i]; CHECK(0, "no words for %s", k); return k; }
const char *T1(const char *en, const char *k, const char *v) { static char b[4][300]; static int q; q = (q + 1) & 3; char f[40]; snprintf(f, sizeof f, "{%s}", k); const char *t = T(en), *p = strstr(t, f); if (!p) { CHECK(0, "%s", t); return t; } snprintf(b[q], 300, "%.*s%s%s", (int)(p - t), t, v, p + strlen(f)); return b[q]; }
static char kv[8][2][40]; const char *store_get(const char *k, const char *d) { for (int i = 0; i < 8; i++) if (!strcmp(kv[i][0], k)) return kv[i][1]; return d; } void store_set(const char *k, const char *v) { for (int i = 0; i < 8; i++) if (!kv[i][0][0] || !strcmp(kv[i][0], k)) { snprintf(kv[i][0], 40, "%s", k); snprintf(kv[i][1], 40, "%s", v); return; } }
void gfx_shadow(float x, float y, float w, float h, float r, float b, uint32_t c) { (void)x; (void)y; (void)w; (void)h; (void)r; (void)b; (void)c; }
void gfx_rrect_v(float x, float y, float w, float h, float r, uint32_t a, uint32_t b) { static int id; id++; out("<linearGradient id=\"g%d\" x2=\"0\" y2=\"1\"><stop offset=\"0\" stop-color=\"%s\"/>", id, "#000"); out("<stop offset=\"1\" stop-color=\"#000\"/></linearGradient>"); (void)a; gfx_rrect(x, y, w, h, r, col_alpha(b, 0.6f)); }
int text_wrap_count(const char *s, float mw, int max, int px, int wt, float tr) { int n = (int)ceilf(text_width(s, px, wt, tr) / mw * 1.06f); return n < 1 ? 1 : n > max ? max : n; }
int text_draw_wrapped(const char *s, float x, float y, float mw, int max, int px, int wt, uint32_t c, float tr, int al, float lh) { int n = text_wrap_count(s, mw, max, px, wt, tr); if (al == ALIGN_START) al = rtlOn ? ALIGN_RIGHT : ALIGN_LEFT; const char *p = s;
  for (int i = 0; i < n; i++) { char b[400]; size_t k = 0, sp = 0; while (p[k] && k < 390) { b[k] = p[k]; b[k + 1] = 0; if (p[k] == ' ') sp = k; if (cw_of(b, px, wt) > mw && sp) { k = sp; break; } k++; } if (i == n - 1) { snprintf(b, sizeof b, "%s", p); k = strlen(p); } else b[k] = 0; text_draw(b, x, y + i * lh, px, wt, c, 0, mw, al); p += k; while (*p == ' ') p++; } return n; }
GLuint img_get_shaped(const char *u, int w, int h, float r, int f) { (void)w; (void)h; (void)r; (void)f; return *u && !strstr(u, "slow") ? 5 : 0; } int img_shaped_failed(const char *u, int w, int h, float r, int f) { (void)w; (void)h; (void)r; (void)f; return strstr(u, "bad") != NULL; }
int ph_picture(GLuint t, float x, float y, float w, float h, float r, uint32_t c) { (void)t; (void)c; keep('i', x, y, w, h); gfx_rrect(x, y, w, h, r, 0xff5a4a6au); return 1; } void ph_surface(float x, float y, float w, float h, float r) { gfx_rrect(x, y, w, h, r, 0xff332c44u); }
static int spoil, blurred; int spoil_mode(void) { return spoil; } int spoil_hidden(const char *a, const char *b, int w, const char *c) { (void)a; (void)b; (void)c; return spoil && !w; } int spoil_blurable(const char *s) { return *s != 0; } void spoil_picture(const char *s, float x, float y, float w, float h, float r) { (void)s; blurred++; ph_surface(x, y, w, h, r); }
static char said[200]; void toast(const char *m, int ms, const char *k) { (void)ms; (void)k; snprintf(said, sizeof said, "%s", m); } static int refreshed; void app_refresh_boards(void) { refreshed++; } int app_mirror_key(int k) { return !rtlOn ? k : k == K_LEFT ? K_RIGHT : k == K_RIGHT ? K_LEFT : k; }
unsigned SDL_GetTicks(void) { static unsigned t = 7; return t += 1237; }
static struct { char name[64], ids[20][16]; int n; } LS[16]; static int nls, profs = 1;
#include "core/lists.h"
#define AL(i) ((i) == LISTS_ALL ? 15 : (i)) /* (everyone's list, the last of these) */
int profiles_count(void) { return profs; }
int lists_n(void) { return nls; } const char *lists_id(int i) { (void)i; return "1"; } const char *lists_name(int i) { return LS[AL(i)].name; } int lists_count(int i) { return LS[AL(i)].n; } int lists_has(int i, const char *id) { i = AL(i); for (int k = 0; k < LS[i].n; k++) if (!strcmp(LS[i].ids[k], id)) return 1; return 0; }
int lists_new(const char *s) { for (int i = 0; i < nls; i++) if (!strcmp(LS[i].name, s)) return i; if (nls >= LISTS_MAX) return -1; memset(&LS[nls], 0, sizeof LS[0]); snprintf(LS[nls].name, 64, "%s", s); return nls++; }
void lists_toggle(int i, const Item *it) { i = AL(i); for (int k = 0; k < LS[i].n; k++) if (!strcmp(LS[i].ids[k], it->id)) { memmove(LS[i].ids[k], LS[i].ids[k + 1], sizeof LS[i].ids[0] * (size_t)(LS[i].n - k - 1)); LS[i].n--; return; } snprintf(LS[i].ids[LS[i].n++], 16, "%s", it->id); } void lists_delete(int i) { if (i == LISTS_ALL) { CHECK(0, "everyone's list deleted"); return; } memmove(&LS[i], &LS[i + 1], sizeof LS[0] * (size_t)(nls - i - 1)); nls--; }
#define Q BQ
#define GAP BGAP
#define pick bpick
#include "ui/btnrow.c"
#undef Q
#undef GAP
#undef pick
#define Q RQ
#include "screens/recap.c"
#undef Q
#define Q SQ
#include "screens/slowcard.c"
#undef Q
#define Q CQ
#include "screens/castrow.c"
#undef Q
#undef D
#undef STEP
#undef X0
#undef PH
#define key ekey
#define tick etick
#define draw edraw
#define act eact
#define close_ eclose
#define C EC
#include "screens/epcard.c"
#undef key
#undef tick
#undef draw
#undef act
#undef close_
#undef C
#undef CW
#undef PAD
#define key kkey
#include "ui/osk.c"
#undef key
#undef GAP
#include "phone.h"
#define key lkey
#define tick ltick
#define draw ldraw
#define act lact
#define close_ lclose
#define C LC
#include "screens/listcard.c"
#undef key
#undef tick
#undef draw
#undef act
#undef close_
#undef C
static const char *dir; static char path_[400]; static const char *path(const char *n, int want) { snprintf(path_, sizeof path_, "%s/eight-%s-%s%s.svg", dir ? dir : "", n, LG[lg], rtlOn ? "-rtl" : ""); return dir && want ? path_ : NULL; }
static int nt; static void inside(const char *what, float x0, float x1) { nt = 0; CHECK(!noff && !ncl, "%s: what it pushed", what); for (int i = 0; i < nbox; i++) if (box[i].what == 't') { nt++; CHECK(box[i].x >= x0 - 1 && box[i].x + box[i].w <= x1 + 1 && box[i].y >= 0 && box[i].y + box[i].h <= SB_H + 4, "%s %s%s: words out (%.0f+%.0f, %.0f)", what, LG[lg], rtlOn ? " rtl" : "", box[i].x, box[i].w, box[i].y); } CHECK(nt > 0, "%s: words", what); }
static const char PLOT[] = "Mentre la citt\xc3\xa0 si prepara alla festa, Anna scopre una lettera nascosta che cambia tutto quello che credeva di sapere su suo padre; Mario intanto accetta un lavoro che non avrebbe mai dovuto accettare, e quando la notte finisce uno dei due non torna a casa.";
static void t_recap(void) {
  if (!lg && !rtlOn) { double d = 86400; CHECK(recap_due(1000, 1000 + 15 * d) && !recap_due(1000, 1000 + 13 * d) && !recap_due(0, 1e9), "two weeks"); store_set("recapAfter", "0"); CHECK(!recap_due(1000, 1e9), "never"); store_set("recapAfter", "7"); CHECK(recap_due(1000, 1000 + 8 * d), "a week"); store_set("recapAfter", "14");
    CHECK(recap_back(1000, 1060) == 0 && recap_back(1000, 1000 + 3600) == 5 && recap_back(1000, 1000 + 2 * d) == 10 && recap_back(1000, 1000 + 20 * d) == 20 && recap_back(0, 1e9) == 5, "a little before"); store_set("resumeBack", "false"); CHECK(recap_back(1000, 1e9) == 0, "off"); store_set("resumeBack", "true");
    recap_open("S1 E4", PLOT, "x", 100); CHECK(recap_key(K_OK) == RECAP_GO && recap_key(K_BACK) == RECAP_GO && recap_key(K_STOP) == RECAP_CLOSE, "the remote"); CHECK(recap_tick(0.01f, 105) == RECAP_NONE && recap_tick(0.01f, 146) == RECAP_GO, "by itself"); recap_key(K_RIGHT); CHECK(recap_key(K_OK) == RECAP_START, "from its beginning"); CHECK(recap_tick(0.01f, 900) == RECAP_NONE, "someone is choosing: it waits"); recap_close(); CHECK(!recap_on() && recap_key(K_OK) == RECAP_NONE, "closed"); }
  for (int s = 0; s < 2; s++) for (int l = 0; l < 3; l++) { char big[1100]; snprintf(big, sizeof big, "%s %s %s", PLOT, PLOT, PLOT); recap_open("S1 E4  \xc2\xb7  La lettera", l == 2 ? big : l ? "Una trama breve, di una riga sola." : PLOT, s ? T1("Added to {list}", "list", "S1 E5 \xc2\xb7 23:10") : "", 100); for (int i = 0; i < 60; i++) recap_tick(1 / 60.0f, 104); svg_open(path(s ? "recap-mid" : "recap", !l)); recap_draw(); svg_close(); inside("recap", 340, 1580); CHECK(recap_ptr(RQ.b.x[0] + 4, RQ.b.y + 4, 1) == RECAP_GO, "pointed at"); recap_close(); for (int i = 0; i < 60; i++) recap_tick(1 / 60.0f, 104); } }
static void t_slow(void) {
  slowcard_open("4K \xc2\xb7 HDR10 \xc2\xb7 Dolby Atmos", "18.4 GB \xc2\xb7 Torrentio", 100); CHECK(slowcard_key(K_OK, 100.3) == SLOWCARD_NONE, "an OK meant for the film"); CHECK(slowcard_key(K_OK, 102) == SLOWCARD_YES && slowcard_key(K_BACK, 102) == SLOWCARD_NO, "yes, no"); slowcard_key(K_RIGHT, 102); CHECK(slowcard_key(K_OK, 102) == SLOWCARD_NO, "stay"); slowcard_key(K_LEFT, 102); CHECK(slowcard_tick(0.01f, 110) == SLOWCARD_NONE && slowcard_tick(0.01f, 126) == SLOWCARD_LATER, "nobody: it goes away");
  for (int i = 0; i < 60; i++) slowcard_tick(1 / 60.0f, 104); svg_open(path("slow", 1)); slowcard_draw(); svg_close(); inside("slow", 40, 1880); slowcard_close(); for (int i = 0; i < 60; i++) slowcard_tick(1 / 60.0f, 104); nbox = 0; slowcard_draw(); CHECK(!nbox && slowcard_tick(0.1f, 900) == SLOWCARD_NONE, "gone"); }
static void t_cast(void) {
  static CastWho w[12]; memset(w, 0, sizeof w); static const char *const N[12] = { "Anna Bianchi", "Mario Rossi", "Luca Verdi", "Giulia Neri", "Un Nome Davvero Lunghissimo Che Non Finisce", "Sara Blu", "Paolo Viola", "Elena Rosa", "Nino Gialli", "Rita Grigi", "Ugo Arancio", "Ada Bruni" }; for (int i = 0; i < 12; i++) { snprintf(w[i].name, sizeof w[i].name, "%s", N[i]); snprintf(w[i].role, sizeof w[i].role, "Personaggio %d", i + 1); snprintf(w[i].img, sizeof w[i].img, "%s", i == 2 ? "" : i == 3 ? "bad" : "a.jpg"); w[i].spoke = i == 5 ? 90 : i == 1 ? 100 : -1; }
  castrow_open("S1 E5  \xc2\xb7  La lettera"); CHECK(castrow_loading() && castrow_key(K_OK) == CASTROW_NONE, "on its way"); for (int i = 0; i < 30; i++) castrow_tick(1 / 60.0f); svg_open(NULL); castrow_draw(); svg_close(); inside("cast", 0, 1920); castrow_set(w, 12); CHECK(!castrow_loading() && !strcmp(castrow_at(0)->name, "Mario Rossi") && !strcmp(castrow_at(1)->name, "Sara Blu") && !strcmp(castrow_at(2)->name, "Anna Bianchi") && !strcmp(castrow_at(11)->name, "Ada Bruni") && !castrow_at(12), "who spoke first, then the others in their order");
  svg_open(path("cast", 1)); castrow_draw(); svg_close(); CHECK(!noff && !ncl, "what it pushed"); for (int i = 0; i < 11; i++) castrow_key(K_RIGHT); CHECK(!strcmp(castrow_sel()->name, "Ada Bruni") && castrow_key(K_OK) == CASTROW_PICK && castrow_key(K_BACK) == CASTROW_CLOSE, "to the end"); nudged = 0; castrow_key(K_RIGHT); CHECK(nudged == 1, "its edge"); for (int i = 0; i < 60; i++) castrow_tick(1 / 60.0f); svg_open(NULL); castrow_draw(); svg_close(); { float at = 96 + CQ.sel * 236.0f - CQ.x.v, x = rtlOn ? SB_W - at - 176 : at; CHECK(x >= 60 && x + 176 <= 1860, "the one in focus on the screen (%.0f)", x); }
  castrow_set(w, 0); CHECK(!castrow_sel() && castrow_key(K_OK) == CASTROW_NONE, "nobody listed"); svg_open(NULL); castrow_draw(); svg_close(); inside("nobody", 0, 1920); castrow_close(); for (int i = 0; i < 60; i++) castrow_tick(1 / 60.0f); }
static char played[SB_VID]; static void play(const char *v) { snprintf(played, sizeof played, "%s", v); }
static void t_ep(void) {
  EpCand *l = calloc(20, sizeof *l); for (int i = 0; i < 20; i++) { snprintf(l[i].vid, SB_VID, "tt9:1:%d", i + 1); snprintf(l[i].name, 160, i == 3 ? "Un titolo di episodio lungo lungo che va su due righe" : "Episodio numero %d", i + 1); snprintf(l[i].plot, sizeof l[i].plot, "%s", PLOT); snprintf(l[i].still, sizeof l[i].still, "s.jpg"); l[i].s = 1; l[i].e = i + 1; l[i].watched = i < 3; }
  if (!lg && !rtlOn) { int c[20] = { 0 }, last = -1, rep = 0, un = 0; unsigned r = 5; for (int i = 0; i < 4000; i++) { r = r * 1103515245u + 12345u; int k = ep_draw(l, 20, 0, last, r >> 8); rep += k == last; last = k; c[k]++; } int lo = 9999; for (int i = 0; i < 20; i++) if (c[i] < lo) lo = c[i]; CHECK(!rep && lo > 120, "all of them, never twice running (%d)", lo); for (int i = 0; i < 200; i++) un += ep_draw(l, 20, 1, 1, (unsigned)i * 7919) > 2; CHECK(!un, "among the watched"); CHECK(ep_draw(l, 1, 0, 0, 3) == 0 && ep_draw(l + 5, 5, 1, -1, 3) == -1 && ep_draw(l, 0, 0, -1, 3) == -1, "one, none"); }
  store_set("randSeen", "false"); epcard_open("tt9", l, 20, play); CHECK(app_overlay == &epScreen && EC.at >= 0, "drawn"); int a = EC.at; epScreen.key(K_RIGHT); epScreen.key(K_OK); CHECK(EC.at != a && EC.on, "another one"); epScreen.key(K_UP); epScreen.key(K_OK); CHECK(EC.seen && EC.at < 3 && !strcmp(store_get("randSeen", ""), "true"), "only watched"); epScreen.key(K_DOWN);
  EC.at = 1; for (int s = 0; s < 3; s++) { spoil = s; if (s) { EC.at = 3; } blurred = 0; for (int i = 0; i < 60; i++) epScreen.tick(1 / 60.0f); svg_open(path("random", !s)); epScreen.draw(); svg_close(); inside("random", 370, 1550); CHECK(blurred == !!s, "a picture that would tell"); } spoil = 0; epScreen.key(K_UP); svg_open(NULL); epScreen.draw(); svg_close(); epScreen.key(K_DOWN);
  epScreen.key(K_LEFT); epScreen.key(K_OK); CHECK(!strcmp(played, "tt9:1:4") && !app_overlay && !EC.on, "played: %s", played); for (int i = 0; i < 60; i++) epScreen.tick(1 / 60.0f); }
static void t_list(void) {
  Item it; memset(&it, 0, sizeof it); snprintf(it.id, sizeof it.id, "tt1"); snprintf(it.name, sizeof it.name, "Il Signore degli Anelli: La Compagnia dell'Anello, edizione estesa da vedere tutta"); nls = 0; refreshed = 0;
  listcard_open(&it); CHECK(LC.stage == 1, "none yet: a new one"); for (int i = 0; i < 40; i++) listScreen.tick(1 / 60.0f); svg_open(path("newlist", 1)); listScreen.draw(); svg_close(); inside("new list", 490, 1430); listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(nls == 1 && !strcmp(LS[0].name, T("Christmas")) && lists_has(0, "tt1") && !app_overlay && refreshed == 1, "made, the title in it");
  lists_new("Con un nome lungo quanto se ne pu\xc3\xb2 scrivere"); lists_new("Per dopo"); listcard_open(&it); CHECK(LC.stage == 0, "the lists"); for (int i = 0; i < 40; i++) listScreen.tick(1 / 60.0f); svg_open(path("lists", 1)); listScreen.draw(); svg_close(); inside("lists", 480, 1440); listScreen.key(K_OK); CHECK(!lists_has(0, "tt1") && LC.on, "taken out"); listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(lists_has(1, "tt1"), "put in");
  listScreen.key(K_RIGHT); listScreen.key(K_OK); CHECK(nls == 3, "asked first"); for (int i = 0; i < 40; i++) listScreen.tick(1 / 60.0f); svg_open(path("delete", 1)); listScreen.draw(); svg_close(); inside("delete", 480, 1440); listScreen.key(K_UP); listScreen.key(K_DOWN); listScreen.key(K_RIGHT); listScreen.key(K_OK); CHECK(nls == 3, "asked again after moving away"); listScreen.key(K_OK); CHECK(nls == 2 && !strcmp(LS[1].name, "Per dopo"), "deleted");
  listScreen.key(K_DOWN); listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(LC.stage == 1, "a new one"); for (int i = 0; i < 9; i++) listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(LC.stage == 2, "typed"); listScreen.key(K_OK); listScreen.key(K_RIGHT); listScreen.key(K_OK); CHECK(!strcmp(LC.name, "Ab"), "a capital first: %s", LC.name); nowT += 1; listScreen.tick(0.01f); phone_types("Con la nonna"); nowT += 1; listScreen.tick(0.01f); CHECK(!strcmp(LC.name, "Con la nonna"), "from the phone: %s", LC.name); phone_types("Ab"); nowT += 1; listScreen.tick(0.01f); for (int i = 0; i < 40; i++) listScreen.tick(1 / 60.0f); svg_open(path("typing", 1)); listScreen.draw(); svg_close(); inside("typing", 490, 1430);
  for (int i = 0; i < 4; i++) listScreen.key(K_DOWN); for (int i = 0; i < 3; i++) listScreen.key(K_RIGHT); listScreen.key(K_OK); CHECK(nls == 3 && !strcmp(LS[2].name, "Ab") && !LC.on, "Done"); listcard_open(&it); listScreen.key(K_BACK); CHECK(!LC.on && !app_overlay, "Back"); for (int i = 0; i < 60; i++) listScreen.tick(1 / 60.0f); }
static void t_everyone(void) { /* more than one profile: the shared list above one's own, with no bin */
  Item it; memset(&it, 0, sizeof it); snprintf(it.id, sizeof it.id, "tt5"); snprintf(it.name, sizeof it.name, "Dune"); nls = 0; profs = 3; LS[15].n = 0; lists_new("Per dopo"); refreshed = 0; listcard_open(&it); CHECK(LC.stage == 0 && LC.f == 0, "the lists"); listScreen.key(K_OK); CHECK(lists_has(LISTS_ALL, "tt5") && !lists_has(0, "tt5"), "in everyone's");
  for (int i = 0; i < 40; i++) listScreen.tick(1 / 60.0f); svg_open(path("everyone", 1)); listScreen.draw(); svg_close(); inside("everyone", 480, 1440); listScreen.key(K_RIGHT); CHECK(!LC.bin, "no bin on it"); listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(lists_has(0, "tt5"), "and in one's own"); listScreen.key(K_RIGHT); listScreen.key(K_OK); listScreen.key(K_OK); CHECK(!nls && LC.stage == 0 && lists_has(LISTS_ALL, "tt5"), "one's own deleted, everyone's still there"); listScreen.key(K_BACK); CHECK(!LC.on && refreshed == 1, "Home told");
  nls = 0; listcard_open(&it); CHECK(LC.stage == 0, "none of one's own: everyone's alone"); listScreen.key(K_DOWN); listScreen.key(K_OK); CHECK(LC.stage == 1, "a new one"); listScreen.key(K_BACK); CHECK(LC.stage == 0 && LC.on, "back to the lists"); listScreen.key(K_BACK); profs = 1; LS[15].n = 0; for (int i = 0; i < 60; i++) listScreen.tick(1 / 60.0f); }
int main(int argc, char **argv) { dir = argc > 1 ? argv[1] : NULL; for (lg = 0; lg < NLG; lg++) for (rtlOn = 0; rtlOn < 2; rtlOn++) { const char *d = dir; if (strcmp(LG[lg], "it") && !(rtlOn && !lg)) dir = NULL; t_recap(); t_slow(); t_cast(); t_ep(); t_list(); t_everyone(); dir = d; } printf("%d checks, %d failed\n", checks, fails); return fails != 0; }
