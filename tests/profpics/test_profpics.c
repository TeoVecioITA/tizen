/* tests/profpics: links (addresses, kinds of file, the picture a page shows for itself), how a picture sits in its circle,
   and GIFs made here frame by frame: what each frame shows, their times, starting again, cut-off and damaged files */
#include "core/profpics.h"
#include "ui/gif.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails, checks;
#define CHECK(c, what) do { checks++; if (!(c)) { fails++; printf("FAIL %s (line %d)\n", what, __LINE__); } } while (0)

static void test_urls(void) {
  CHECK(pic_url_ok("https://i.imgur.com/a.gif") && pic_url_ok("HTTP://x.org/a?b=c&d=%20#e"), "addresses");
  CHECK(!pic_url_ok(NULL) && !pic_url_ok("") && !pic_url_ok("ciao") && !pic_url_ok("ftp://a.b/c") && !pic_url_ok("file:///a") && !pic_url_ok("data:image/png;base64,AA") && !pic_url_ok("https://") && !pic_url_ok("https:///abc") && !pic_url_ok("https://a.b/c d") && !pic_url_ok("https://a.b/\"x") && !pic_url_ok("https://a.b/\nx"), "not addresses");
  char u[700]; memset(u, 'a', sizeof u); memcpy(u, "https://a.b/", 12); u[PIC_URL - 1] = 0; CHECK(pic_url_ok(u), "the longest kept"); u[PIC_URL - 1] = 'a'; u[PIC_URL] = 0; CHECK(!pic_url_ok(u), "one longer");
  unsigned char png[32] = "\x89PNG\r\n\x1a\n\0\0\0\rIHDR\0\0\1\0\0\0\1\0", gif[16] = "GIF89a\x10\0\x10\0", webp[32] = "RIFF\x20\0\0\0WEBPVP8X\x0a\0\0\0", jpg[16] = "\xff\xd8\xff\xe0";
  CHECK(pic_kind(png, 32) == PIC_STILL && pic_kind(jpg, 16) == PIC_STILL && pic_kind(gif, 16) == PIC_GIF && pic_kind(webp, 32) == PIC_STILL, "pictures");
  webp[20] = 2; CHECK(pic_kind(webp, 32) == PIC_WEBPS, "a moving WebP"); { char o[64]; CHECK(pic_as_gif("https://m.g/a.webp?x=1", o, sizeof o) && !strcmp(o, "https://m.g/a.gif?x=1") && pic_as_gif("https://m.g/a.WEBP", o, sizeof o) && !pic_as_gif("https://m.g/a.png", o, sizeof o) && !pic_as_gif("https://m.g/a.webp", o, 12) && !pic_as_gif("", o, sizeof o), "the GIF beside it"); } png[16] = 1; CHECK(pic_kind(png, 32) == PIC_NONE, "a PNG as large as a wall"); gif[7] = gif[9] = 0xff; CHECK(pic_kind(gif, 16) == PIC_NONE, "a GIF as large");
  CHECK(pic_kind((const unsigned char *)"  \n<!DOCTYPE html><html>", 24) == PIC_PAGE && pic_kind((const unsigned char *)"<html lang=\"it\"><head>", 22) == PIC_PAGE, "pages");
  CHECK(pic_kind((const unsigned char *)"\0\0\0\x20" "ftypavif\0\0\0\0", 16) == PIC_NONE && pic_kind((const unsigned char *)"{\"error\":\"not here\"}", 20) == PIC_NONE && pic_kind(gif, 5) == PIC_NONE && pic_kind(NULL, 0) == PIC_NONE, "none of them"); }

static void test_page(void) { char o[PIC_URL];
#define IS(h, b, w, what) do { int ok_ = pic_page_image(h, b, o, sizeof o); CHECK(ok_ && !strcmp(o, w), what); } while (0)
  IS("<html><head><meta property=\"og:image\" content=\"https://m.t/a.gif?x=1&amp;y=2\"></head>", "https://t.com/v", "https://m.t/a.gif?x=1&y=2", "a page's picture");
  IS("<meta content='//m.t/a.jpg' name='twitter:image'/>", "https://t.com/v", "https://m.t/a.jpg", "its words the other way round, no scheme");
  IS("<META PROPERTY=og:image CONTENT=/i/a.png>", "https://t.com/v/x?y", "https://t.com/i/a.png", "no quotes, on the same host");
  IS("<meta name=\"twitter:image\" content=\"https://m.t/small.jpg\"><meta property=\"og:image\" content=\"https://m.t/big.jpg\">", NULL, "https://m.t/big.jpg", "og:image first");
  IS("<meta name=\"description\" content=\"a > b, property='og:image' content='https://bad/x'\"><meta property=\"og:image\" content=\"https://m.t/a.jpg\">", NULL, "https://m.t/a.jpg", "words inside another's text");
  CHECK(!pic_page_image("<html><body>nothing</body></html>", NULL, o, sizeof o) && !pic_page_image("<meta property=\"og:image\" content=\"\">", NULL, o, sizeof o) && !pic_page_image("<meta property=\"og:image\" content=\"javascript:x\">", NULL, o, sizeof o) && !pic_page_image("<meta property=\"og:image\" content=\"https://m.t/a", NULL, o, sizeof o) && !pic_page_image("<meta", NULL, o, sizeof o) && !pic_page_image("", NULL, o, sizeof o), "none"); }

/* ---- GIFs, made here: 8 x 8, colours 0 red 1 green 2 blue 3 see-through, each dot a code of its own ---- */
static unsigned char G[4000]; static int gn;
static void by(int b) { G[gn++] = (unsigned char)b; } static void w16(int v) { by(v & 255); by(v >> 8); }
static void g_head(void) { gn = 0; memcpy(G, "GIF89a", 6); gn = 6; w16(8); w16(8); by(0x80 | 6); by(0); by(0); for (int i = 0; i < 128; i++) { by(i == 0 ? 255 : 0); by(i == 1 ? 255 : 0); by(i == 2 ? 255 : 0); } }
static void g_frame(int x, int y, int w, int h, int col, int dispose, int trans, int cs) {
  by(0x21); by(0xf9); by(4); by(dispose << 2 | (trans >= 0)); w16(cs); by(trans >= 0 ? trans : 0); by(0);
  by(0x2c); w16(x); w16(y); w16(w); w16(h); by(0); by(7); by(w * h + 2); by(128); for (int i = 0; i < w * h; i++) by(col); by(129); by(0); }
static int at(const unsigned char *f, int x, int y) { const unsigned char *p = f + (y * 8 + x) * 4; return !p[3] ? 3 : p[0] > 200 ? 0 : p[1] > 200 ? 1 : p[2] > 200 ? 2 : 9; }
static void test_gif(void) { int w, h, ms; const unsigned char *f;
  g_head(); g_frame(0, 0, 8, 8, 0, 1, -1, 5); g_frame(2, 2, 2, 2, 1, 3, -1, 0); g_frame(5, 5, 2, 2, 2, 2, -1, 20); g_frame(0, 0, 1, 1, 3, 1, 3, 7); by(0x3b);
  Gif *g = gif_open(G, (size_t)gn); CHECK(g, "opened"); if (!g) return;
  for (int round = 0; round < 3; round++) {
    f = gif_next(g, &w, &h, &ms); CHECK(f && w == 8 && h == 8 && ms == 50 && at(f, 0, 0) == 0 && at(f, 2, 2) == 0 && at(f, 5, 5) == 0, "the first: all red");
    f = gif_next(g, &w, &h, &ms); CHECK(f && ms == 100 && at(f, 2, 2) == 1 && at(f, 3, 3) == 1 && at(f, 4, 4) == 0, "the second: green in it, no time of its own");
    f = gif_next(g, &w, &h, &ms); CHECK(f && ms == 200 && at(f, 2, 2) == 0 && at(f, 5, 5) == 2, "the third: the green put back as it was");
    f = gif_next(g, &w, &h, &ms); CHECK(f && ms == 70 && at(f, 5, 5) == 0 && at(f, 0, 0) == 0, "the fourth: the blue gone, a see-through dot"); CHECK(gif_moves(g), "it moves"); }
  gif_close(g); int whole = gn;
  for (int n = 0; n <= whole; n++) { unsigned char *c = malloc((size_t)n + 1); memcpy(c, G, (size_t)n); g = gif_open(c, (size_t)n); for (int k = 0; g && k < 9; k++) gif_next(g, &w, &h, &ms); gif_close(g); free(c); } /* cut anywhere */
  unsigned r = 7; for (int t = 0; t < 20000; t++) { unsigned char *c = malloc((size_t)whole); memcpy(c, G, (size_t)whole); for (int k = 0; k < 4; k++) { r = r * 1103515245u + 12345u; c[10 + (r >> 8) % (unsigned)(whole - 10)] = (unsigned char)(r >> 20); } g = gif_open(c, (size_t)whole); for (int k = 0; g && k < 6; k++) gif_next(g, &w, &h, &ms); gif_close(g); free(c); } /* damaged */
  checks += 2;
  g_head(); g_frame(0, 0, 8, 8, 1, 0, -1, 0); by(0x3b); g = gif_open(G, (size_t)gn); f = gif_next(g, &w, &h, &ms); CHECK(f && at(f, 1, 1) == 1 && gif_moves(g), "one frame: not known yet"); f = gif_next(g, &w, &h, &ms); CHECK(f && at(f, 1, 1) == 1 && !gif_moves(g), "one frame only: still"); gif_close(g);
  CHECK(!gif_open((const unsigned char *)"\x89PNG\r\n\x1a\n0123456789", 18) && !gif_open(G, 5) && !gif_open(NULL, 0), "not a GIF"); gif_close(NULL); }

/* how a picture sits in its circle */
static void test_frame(void) {
  { FaceFrame f = pf_make(0.4, 0.25, 1.5); CHECK(f.x == 400 && f.y == 250 && f.z == 150, "frame"); CHECK(!pf_make(0.4, 7, 1.5).z && !pf_make(-0.1, 0.2, 1).z && !pf_make(0.4, 0.2, 90).z && !pf_make(0.4, 0.2, 0).z, "no such frame"); }
  float x, y, s; FaceFrame none = { 0, 0, 0 }; pf_box(&none, 200, 300, &x, &y, &s); CHECK(x == 0 && y == 0 && s == 200, "frame"); pf_box(NULL, 300, 200, &x, &y, &s); CHECK(x == 50 && y == 0 && s == 200, "frame");
  static const float W[] = { 200, 1600, 500, 230 }, H[] = { 300, 900, 500, 1000 };
  for (int i = 0; i < 4; i++) { float w = W[i], h = H[i], a, b, c; FaceFrame f = pf_said(&none, w, h); pf_box(&none, w, h, &a, &b, &c); pf_box(&f, w, h, &x, &y, &s); CHECK(x - a < w / 500 && a - x < w / 500 && y - b < h / 500 && b - y < h / 500 && s == c, "frame"); /* (said in numbers: the same place) */
    unsigned r = 5; for (int k = 0; k < 3000; k++) { r = r * 1103515245u + 12345; int d = (int)(r >> 16) % 6; FaceFrame o = f; f = pf_move(f, w, h, d == 0 ? 1 : d == 1 ? -1 : 0, d == 2 ? 1 : d == 3 ? -1 : 0, d == 4 ? 1 : d == 5 ? -1 : 0);
      CHECK(f.x >= 0 && f.x <= 1000 && f.y >= 0 && f.y <= 1000 && f.z >= PF_FAR && f.z <= PF_NEAR, "frame"); CHECK(pf_make(f.x / 1000.0, f.y / 1000.0, f.z / 100.0).z == f.z, "frame"); /* (one that can always be kept) */
      if (d == 0 && o.x < 1000) CHECK(f.x > o.x, "frame");
      if (d == 3 && o.y > 0) CHECK(f.y < o.y, "frame");
      if (d == 4 && o.z < PF_NEAR) CHECK(f.z > o.z, "frame");
      if (d == 5 && o.z > PF_FAR) CHECK(f.z < o.z, "frame"); }
    for (int k = 0; k < 90; k++) f = pf_move(f, w, h, 0, 0, -1);
    CHECK(f.z == PF_FAR, "frame");
    for (int k = 0; k < 90; k++) f = pf_move(f, w, h, 0, 0, 1);
    CHECK(f.z == PF_NEAR, "frame"); } }
int main(void) { test_frame(); test_urls(); test_page(); test_gif();
  printf(fails ? "%d of %d checks FAILED\n" : "all ok (%d checks)\n", fails ? fails : checks, checks); return fails ? 1 : 0; }
