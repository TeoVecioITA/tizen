/* tests/picframe: the page a profile's picture is moved in its circle from (src/screens/whos.c, the page itself, driven by
   the remote's keys): the picture on the screen goes the way the arrow says and never leaves its circle empty-handed, what is
   shown while it is moved is what is kept, Reset gives the app's own framing. Given a folder, it writes the page there */
#include "svg.h"
#include "screens/whos.c"
#include "ui/facepic.c"
static const char *const IT[][2] = { { "Left / right", "Orizzontale" }, { "Up / down", "Verticale" }, { "Reset", "Ripristina" }, { "Done", "Fine" }, { "Face", "Volto" }, { "Colour", "Colore" }, { "Lock", "Blocco" }, { "Delete", "Elimina" }, { "Adjust picture", "Inquadra la foto" } };
const char *T(const char *k) { for (size_t i = 0; i < sizeof IT / sizeof *IT; i++) if (!strcmp(IT[i][0], k)) return IT[i][1]; return k; }
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { if (++fails < 30) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } } while (0)
/* one profile, its picture */
static Profile me; static const float AS = 230.0f / 345;
const Profile *profiles_get(const char *id) { return !strcmp(id, me.id) ? &me : NULL; } const Profile *profiles_at(int i) { return i ? NULL : &me; } int profiles_count(void) { return 1; } int profiles_locked(const char *id) { (void)id; return 0; }
void profiles_short(const char *in, char *o, size_t cap) { snprintf(o, cap, "%s", in); }
int profiles_set_frame(const char *id, FaceFrame f) { (void)id; me.fr = f; return 1; }
GLuint img_get(const char *u, int w, int h, float *a) { (void)u; (void)w; (void)h; if (a) *a = AS; return 7; }
GLuint img_get_framed(const char *u, int s, const FaceFrame *f, int ask, int *st) { (void)u; (void)s; (void)f; (void)ask; if (st) *st = 1; return 7; }
float gfx_tex_fade(GLuint t) { (void)t; return 1; }
void face_draw(unsigned s, int p, float x, float y, float d, const FaceLife *l, float a) { (void)s; (void)p; (void)l; (void)a; gfx_circle(x, y, d / 2, 0xff775533u); }
void face_colors(int p, uint32_t *a, uint32_t *b) { (void)p; if (a) *a = 0xff775533u; if (b) *b = 0xff553322u; } uint32_t face_glow(unsigned a, int b) { (void)a; (void)b; return 0xff9a7bf5u; }
void ph_circle(float x, float y, float r) { gfx_circle(x, y, r, WHITE_A(20)); } void gfx_shadow(float x, float y, float w, float h, float r, float b, uint32_t c) { (void)x; (void)y; (void)w; (void)h; (void)r; (void)b; (void)c; }
void orbs_push(Orbs *o, int w, float k) { (void)o; (void)w; (void)k; } float osk_height(void) { return 0; }
static float shotX, shotY, shotW, shotH;
static void show(const char *dir, const char *name) { char p[400]; snprintf(p, sizeof p, "%s/%s.svg", dir ? dir : "", name); svg_open(dir ? p : NULL); nhit = 0; draw_edit(0); svg_close();
  for (int i = 0; i < nbox; i++) if (box[i].what == 'i') { shotX = box[i].x; shotY = box[i].y; shotW = box[i].w; shotH = box[i].h; break; } }
static void pass(void) { for (int i = 0; i < 90; i++) { nowT += 1 / 60.0; tween_tick(&W.subK, 1 / 60.0f); show(NULL, ""); } }
int main(int argc, char **argv) { const char *dir = argc > 1 ? argv[1] : NULL; picHref = argc > 2 ? argv[2] : picHref;
  snprintf(me.id, sizeof me.id, "main"); snprintf(me.name, sizeof me.name, "Teo"); snprintf(me.pic, sizeof me.pic, "https://a.b/tanjiro.png");
  me.fr = (FaceFrame){ 500, 400, 125 }; /* (a character's, from an app that had them: its address and where its face is) */
  W.open = 1; W.mode = M_EDIT; W.edAt = -100; W.modeAt = 0; snprintf(W.edId, sizeof W.edId, "main"); snprintf(W.name, sizeof W.name, "Teo"); snprintf(W.pic, sizeof W.pic, "%s", me.pic); W.fr = me.fr; W.row = ER_FACE; W.efx = 520; W.efy = 470; W.efd = ED_FACE;
  pass(); show(dir, "1-riga"); W.modeAt = 0; nowT = 100; key(K_DOWN); CHECK(W.row == ER_ADJ, "down to its row, not %d", W.row); key(K_DOWN); CHECK(W.row == ER_COL, "then the colour"); key(K_UP); key(K_OK); CHECK(W.sub && W.row == ER_ADJ, "opened");
  pass(); CHECK(W.asp > 0.66f && W.asp < 0.67f, "its shape known"); show(dir, "2-inquadra");
  CHECK(fabsf(shotW / shotH - AS) < 0.001f, "not stretched"); CHECK(fabsf(shotX + shotW * 0.5f - 520) < 1 && fabsf(shotY + shotH * 0.4f - 470) < 1, "the face in the circle's middle"); CHECK(fabsf(shotW - ED_FACE * 1.25f) < 1, "as close as said");
  float w0 = shotW, x0, y0; for (int i = 0; i < 5; i++) key(K_RIGHT); pass(); CHECK(shotW > w0 * 1.2f, "closer"); key(K_DOWN); x0 = shotX; for (int i = 0; i < 3; i++) key(K_RIGHT); pass(); CHECK(shotX < x0 - 10, "right: what is at the right comes in"); key(K_DOWN); y0 = shotY; for (int i = 0; i < 4; i++) key(K_RIGHT); pass(); CHECK(shotY < y0 - 10, "down: what is below comes in"); show(dir, "3-spostata");
  /* the crop kept is the one seen */
  FaceFrame f = W.fr; float bx, by, bs; pf_box(&f, AS, 1, &bx, &by, &bs); CHECK(fabsf(shotX - (520 - ED_FACE / 2 - bx * ED_FACE / bs)) < 0.5f && fabsf(shotY - (470 - ED_FACE / 2 - by * ED_FACE / bs)) < 0.5f, "seen and kept differ");
  key(K_BACK); CHECK(!W.sub && !memcmp(&me.fr, &f, sizeof f), "Back keeps it"); pass(); key(K_OK); pass(); W.ai = AR_ZOOM; for (int i = 0; i < 60; i++) key(K_LEFT); pass(); show(dir, "4-intera"); CHECK(W.fr.z == PF_FAR, "as far as it goes"); CHECK(hypotf(shotW, shotH) <= ED_FACE + 1, "all of it inside the circle: %.0f x %.0f", shotW, shotH);
  key(K_DOWN); key(K_DOWN); key(K_DOWN); CHECK(W.ai == AR_RESET, "Reset"); key(K_OK); CHECK(W.fr.z == 0 && !strcmp(W.pic, me.pic), "the app's own framing back"); key(K_DOWN); key(K_OK); CHECK(!W.sub && me.fr.z == 0 && me.pic[0], "Done"); pass();
  { key(K_OK); pass(); int h = -1; for (int i = 0; i < nhit; i++) if (hits[i].a == AR_ZOOM && hits[i].b == 1) h = i; CHECK(h >= 0, "a sign to click"); FaceFrame a = W.fr; act_adj(AR_ZOOM, 1); CHECK(W.fr.z > a.z, "clicked: closer"); key(K_BACK); }
  W.pic[0] = 0; me.pic[0] = 0; W.row = ER_FACE; key(K_DOWN); CHECK(W.row == ER_COL, "no picture: no such row"); key(K_UP); CHECK(W.row == ER_FACE, "and back up"); pass(); show(dir, "5-senza-foto");
  printf("%d checks, %d failed\n", checks, fails); return fails != 0; }
