/* tests/marksfx: src/screens/tasteoffer.c as it is, the app around it made up */
#include "screens/tasteoffer.c"
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)
uint32_t ACC, ACC2, ACC3, ACC_D, ACC_FG; Screen *app_overlay; static double now_ = 50; double app_now(void) { return now_; } int app_rtl(void) { return 0; } int app_mirror_key(int k) { return k; } unsigned i18n_gen(void) { return 1; }
static int refreshed, marked, markN; static char said[80]; void app_refresh_boards(void) { refreshed++; } void toast(const char *m, int ms, const char *k) { snprintf(said, sizeof said, "%s", m); } void sound_focus(void) {} void sound_play(int s) {}
void taste_set_mark(const char *id, const char *type, int m) { marked = m; markN++; } const char *taste_mark_name(int m) { return m == TASTE_LOVE ? "Love" : m == TASTE_LIKE ? "Like" : "Not for me"; } const char *taste_mark_icon(int m) { return m == TASTE_LOVE ? "tm_love" : m == TASTE_LIKE ? "tm_like" : "tm_no"; }
float text_width(const char *s, int px, int wt, float tr) { return strlen(s) * px * 0.5f; } float text_draw(const char *s, float x, float y, int px, int wt, uint32_t c, float tr, float mw, int al) { return 0; }
static int pushed; void gfx_opacity_push(float k) { pushed++; } void gfx_opacity_pop(void) { pushed--; } void gfx_scale_push(float a, float b, float x, float y) { pushed++; } void gfx_scale_pop(void) { pushed--; }
static float clipY = -1, clipH; void gfx_clip_push(float x, float y, float w, float h) { pushed++; clipY = y; clipH = h; } void gfx_clip_pop(void) { pushed--; }
void gfx_rect(float x, float y, float w, float h, uint32_t c) {} void gfx_rrect(float x, float y, float w, float h, float r, uint32_t c) {} void gfx_ring(float x, float y, float w, float h, float r, float t, uint32_t c) {} void gfx_shadow(float x, float y, float w, float h, float r, float b, uint32_t c) {} void gfx_circle(float x, float y, float r, uint32_t c) {}
void lglass_accent(float x, float y, float w, float h, float r, float a) {} void hit_add(float x, float y, float w, float h, HitFn f, HitFn a, int i, int b) {}
static int empty, redN; static float handY; void icon_draw(const char *n, float x, float y, float s, uint32_t c) { empty += !strcmp(n, "tm_none"); redN += c == RGB(0xf2, 0x3b, 0x55); } void icon_draw_rot(const char *n, float x, float y, float s, uint32_t c, float d) { handY = y; }
static void frame(double dt) { now_ += dt; if (app_overlay) app_overlay->tick((float)dt); empty = redN = 0; clipY = -1; offer.draw(); CHECK(!pushed, "what it pushed"); }
int main(void) {
  Item it; memset(&it, 0, sizeof it); snprintf(it.id, sizeof it.id, "tt1"); snprintf(it.type, sizeof it.type, "movie");
  tasteoffer_show(&it); frame(0.4); CHECK(tasteoffer_open() && !redN, "offered"); offer.key(K_OK); CHECK(marked == TASTE_LOVE && markN == 1 && tasteoffer_open() && !said[0], "kept at once, the card still there");
  float last = 1e9f; for (int i = 0; i < 4; i++) { frame(0.1); CHECK(empty == 1 && redN == 1 && clipY < last, "filling, %d", i); last = clipY; } frame(0.15); CHECK(!empty && redN == 1 && clipY < 0, "full");
  offer.key(K_OK); offer.key(K_RIGHT); CHECK(markN == 1 && O.sel == 0 && tasteoffer_open(), "one answer"); CHECK(!refreshed, "the rows wait"); frame(0.6); CHECK(!tasteoffer_open() && !app_overlay && !strcmp(said, "Love") && refreshed == 1, "then it goes");
  said[0] = 0; tasteoffer_show(&it); frame(0.4); offer.key(K_RIGHT); frame(0.1); CHECK(!redN, "a new one: nothing taken"); offer.key(K_OK); frame(0.01); float y0 = handY; frame(0.2); CHECK(marked == TASTE_LIKE && handY < y0 - 5, "the thumb jumps"); frame(0.7); CHECK(fabsf(handY - y0) < 1.5f, "and is back"); offer.key(K_BACK); CHECK(!tasteoffer_open() && !strcmp(said, "Like") && refreshed == 2, "Back before its end");
  tasteoffer_show(&it); frame(0.4); offer.key(K_RIGHT); offer.key(K_RIGHT); offer.key(K_OK); frame(0.01); y0 = handY; frame(0.2); CHECK(marked == TASTE_NO && handY > y0 + 5, "the other dips"); frame(1);
  said[0] = 0; tasteoffer_show(&it); frame(0.4); int n = markN; offer.key(K_BACK); CHECK(!tasteoffer_open() && markN == n && !said[0], "Back: no mark"); tasteoffer_show(&it); frame(10); CHECK(!tasteoffer_open() && markN == n, "left alone");
  printf("marksfx: %d checks, %d failed\n", checks, fails); return fails != 0; }
