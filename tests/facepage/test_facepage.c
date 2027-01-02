/* tests/facepage: the page a profile's face is chosen on (src/screens/whos.c, the page itself, driven by the remote's keys
   and the mouse): it opens on the tab and the cell of what the profile has, the objects' grid behaves as the characters',
   picking either takes a picture away, and a picture stays until then. Given a folder, it writes the page there */
#include "svg.h"
#include "screens/whos.c"
#include "ui/facepic.c"
static const char *const IT[][2] = { { "Drawn", "Disegnate" }, { "Objects", "Oggetti" }, { "Your link", "Il tuo link" }, { "Face", "Volto" }, { "Colour", "Colore" }, { "Lock", "Blocco" }, { "Adjust picture", "Inquadra la foto" }, { "Scan with your phone and paste the link to an image or a GIF", "Inquadra con il telefono e incolla il link" } };
const char *T(const char *k) { for (size_t i = 0; i < sizeof IT / sizeof *IT; i++) if (!strcmp(IT[i][0], k)) return IT[i][1]; return k; }
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { if (++fails < 30) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } } while (0)
/* one profile */
static Profile me;
const Profile *profiles_get(const char *id) { return !strcmp(id, me.id) ? &me : NULL; } const Profile *profiles_at(int i) { return i ? NULL : &me; } int profiles_count(void) { return 1; } int profiles_locked(const char *id) { (void)id; return 0; }
void profiles_short(const char *in, char *o, size_t cap) { snprintf(o, cap, "%s", in); }
int profiles_set_face(const char *id, unsigned seed, int pal) { (void)id; me.seed = seed; me.pal = pal; return 1; }
int profiles_set_pic(const char *id, const char *u, int anim) { (void)id; snprintf(me.pic, sizeof me.pic, "%s", u); me.anim = anim; memset(&me.fr, 0, sizeof me.fr); return 1; }
int profiles_set_frame(const char *id, FaceFrame f) { (void)id; me.fr = f; return 1; }
/* the pictures, the phone's link: there, and nothing sent */
static int pics; GLuint img_get_framed(const char *u, int s, const FaceFrame *f, int ask, int *st) { (void)u; (void)s; (void)f; (void)ask; if (st) *st = 1; pics++; return 7; }
float gfx_tex_fade(GLuint t) { (void)t; return 1; }
int httpd_url(const char *s, char *o, size_t cap) { (void)s; snprintf(o, cap, "http://tv.local:8099/t/abc/pic"); return 1; } void httpd_url_shown(const char *u, char *o, size_t cap) { snprintf(o, cap, "%s", u); } int httpd_pic(int since, char *o, size_t cap) { (void)since; (void)o; (void)cap; return 0; }
int qr_draw(const char *t, float x, float y, float s, float r, float p) { (void)t; (void)p; gfx_rrect(x, y, s, s, r, 0xffffffffu); return 1; }
int text_draw_wrapped(const char *s, float x, float y, float w, int n, int px, int wt, uint32_t c, float tr, int al, float lh) { (void)n; (void)lh; text_draw(s, x, y, px, wt, c, tr, w, al); return 1; }
/* the shapes the faces are made of */
void gfx_rrect_v(float x, float y, float w, float h, float r, uint32_t a, uint32_t b) { gfx_rrect(x, y, w, h, r, col_mix(a, b, 0.5f)); }
void gfx_shadow(float x, float y, float w, float h, float r, float b, uint32_t c) { out("<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" rx=\"%.1f\" fill=\"%s\" style=\"filter:blur(%.1fpx)\"/>\n", x, y, w, h, r, col(c), b * 0.55f); }
void ph_circle(float x, float y, float r) { gfx_circle(x, y, r, WHITE_A(20)); } void ph_box(float x, float y, float w, float h, float r) { gfx_rrect(x, y, w, h, r, WHITE_A(20)); }
void orbs_push(Orbs *o, int w, float k) { (void)o; (void)w; (void)k; } float osk_height(void) { return 0; }
static int cells, tabs;
static void show(const char *dir, const char *name) { char p[400]; snprintf(p, sizeof p, "%s/volto-%s.svg", dir ? dir : "", name); svg_open(dir ? p : NULL); nhit = 0; draw_edit(0); svg_close();
  cells = tabs = 0; for (int i = 0; i < nhit; i++) { cells += hits[i].f == hit_cell; tabs += hits[i].f == hit_tab; } }
static void pass(void) { for (int i = 0; i < 60; i++) { nowT += 1 / 60.0; face_tick(1 / 60.0f); tween_tick(&W.subK, 1 / 60.0f); faces_tick(); show(NULL, ""); } }
/* the editor of a profile with this face, its faces opened by OK on the row */
static void open_on(unsigned seed, const char *pic) { me.seed = seed; me.pal = 4; snprintf(me.pic, sizeof me.pic, "%s", pic); me.fr = (FaceFrame){ 0, 0, 0 }; if (*pic) me.fr = (FaceFrame){ 500, 400, 125 };
  W.seed = me.seed; W.pal = me.pal; snprintf(W.pic, sizeof W.pic, "%s", pic); W.anim = 0; W.fr = me.fr; W.row = ER_FACE; W.sub = 0; tween_set(&W.subK, 0); key(K_OK); pass(); }
int main(int argc, char **argv) { const char *dir = argc > 1 ? argv[1] : NULL;
  snprintf(me.id, sizeof me.id, "main"); snprintf(me.name, sizeof me.name, "Teo"); nowT = 100;
  W.open = 1; W.mode = M_EDIT; W.edAt = -100; W.modeAt = 0; snprintf(W.edId, sizeof W.edId, "main"); snprintf(W.name, sizeof W.name, "Teo"); W.efx = 520; W.efy = 470; W.efd = ED_FACE;
  /* a character: its tab, its cell; the objects one tab away */
  open_on(6, ""); CHECK(W.sub && W.sec == FS_DRAWN && !W.onTabs && W.gsel == 6, "opens on the character it has (tab %d, cell %d)", W.sec, W.gsel); CHECK(cells == 16 && tabs == 3, "%d cells under %d tabs", cells, tabs);
  key(K_UP); CHECK(W.gsel == 2 && !W.onTabs, "a row up"); key(K_UP); CHECK(W.onTabs, "then the tabs"); key(K_RIGHT); CHECK(W.sec == FS_OBJ && W.onTabs && W.gsel == 0, "the objects, from the first"); pass(); CHECK(cells == 16, "%d objects", cells);
  key(K_DOWN); CHECK(!W.onTabs && W.gsel == 0, "into them"); pass(); show(dir, "1-oggetti"); CHECK(me.seed == 6, "looking changes nothing");
  key(K_RIGHT); CHECK(W.gsel == 1, "the dice"); pass(); show(dir, "2-dadi"); key(K_OK); CHECK(!W.sub && me.seed == FACE_OBJ0 + 1 && W.seed == me.seed && me.pal == 4, "OK takes them, on the same colour (%u)", me.seed); pass(); show(dir, "3-scelti");
  /* opened again: on what it has now; every cell reached, none past the edges */
  key(K_OK); CHECK(W.sec == FS_OBJ && !W.onTabs && W.gsel == 1, "opens on the object it has (tab %d, cell %d)", W.sec, W.gsel);
  key(K_LEFT); CHECK(W.gsel == 0, "left"); { int o = nudged; key(K_LEFT); CHECK(W.gsel == 0 && nudged == o + 1, "no further left"); } for (int i = 0; i < 3; i++) key(K_DOWN);
  CHECK(W.gsel == 12, "down to the last row"); { int o = nudged; key(K_DOWN); CHECK(W.gsel == 12 && nudged == o + 1, "no further down"); } for (int i = 0; i < 3; i++) key(K_RIGHT);
  CHECK(W.gsel == 15, "the last one"); { int o = nudged; key(K_RIGHT); CHECK(W.gsel == 15 && nudged == o + 1, "no further right"); } key(K_BACK); CHECK(!W.sub && me.seed == FACE_OBJ0 + 1, "Back: the same as before");
  /* from an object to the characters */
  key(K_OK); key(K_UP); CHECK(W.onTabs, "the first row: up to the tabs"); key(K_LEFT); CHECK(W.sec == FS_DRAWN && W.gsel == 0, "the characters, from the first"); key(K_OK); key(K_RIGHT); key(K_OK); CHECK(me.seed == 1 && !W.sub, "a character again (%u)", me.seed);
  /* a picture (a character's from an app that had them, or a link): its tab is the link's; it stays until another face is taken */
  const char *pic = "https://a.b/spider.png"; open_on(FACE_OBJ0 + 9, pic); CHECK(W.sec == FS_LINK && W.onTabs && cells == 0 && tabs == 3, "a picture: the link's page"); show(dir, "4-link");
  { int o = nudged; key(K_RIGHT); key(K_DOWN); CHECK(W.sec == FS_LINK && W.onTabs && nudged == o + 2, "nothing past it or in it"); }
  key(K_LEFT); CHECK(W.sec == FS_OBJ && W.gsel == 9, "the object under the picture"); pics = 0; pass(); CHECK(pics > 0, "on the tabs the picture shows"); key(K_DOWN); pics = 0; show(NULL, ""); CHECK(pics == 0, "on the grid the object does"); key(K_BACK); CHECK(!strcmp(me.pic, pic) && !strcmp(W.pic, pic) && me.fr.z == 125, "Back: the picture kept, as it was framed");
  pass(); key(K_OK); key(K_LEFT); key(K_OK); key(K_OK); CHECK(me.seed == FACE_OBJ0 + 9 && !me.pic[0] && !W.pic[0] && !W.fr.z && !W.sub, "an object taken: the picture gone");
  /* the mouse: what its pointer is on, and the OK a click is */
  open_on(3, ""); hit_tab(FS_OBJ, 0); CHECK(W.sec == FS_OBJ && W.onTabs, "the tab under the pointer"); pass(); int h = -1; for (int i = 0; i < nhit; i++) if (hits[i].f == hit_cell && hits[i].a == 7) h = i;
  CHECK(h >= 0, "a cell to point at"); if (h >= 0) hits[h].f(hits[h].a, hits[h].b); CHECK(W.gsel == 7 && !W.onTabs, "the cell under the pointer"); key(K_OK); CHECK(me.seed == FACE_OBJ0 + 7, "clicked");
  rtlOn = 1; open_on(FACE_OBJ0, ""); show(dir, "5-rtl"); CHECK(cells == 16, "right to left"); rtlOn = 0;
  printf("%d checks, %d failed\n", checks, fails); return fails != 0; }
