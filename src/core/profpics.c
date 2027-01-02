/* A profile's picture: its place in the circle, a link's answers (see profpics.h). */
#include "core/profpics.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>

int pic_url_ok(const char *u) {
  if (!u) return 0;
  size_t n = strlen(u), k = !strncasecmp(u, "https://", 8) ? 8 : !strncasecmp(u, "http://", 7) ? 7 : 0;
  if (!k || n <= k + 3 || n >= PIC_URL || u[k] == '/' || u[k] == '?' || u[k] == '#') return 0;
  for (const unsigned char *p = (const unsigned char *)u; *p; p++) if (*p <= 0x20 || *p == 0x7f || strchr("\"<>\\`", *p)) return 0;
  return 1; }

/* ---- how a picture sits in its circle ---- */
static float clampd(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
FaceFrame pf_make(double x, double y, double z) { FaceFrame f = { 0, 0, 0 }; if (!(x >= 0 && x <= 1 && y >= 0 && y <= 1 && z >= PF_FAR / 100.0 && z <= PF_NEAR / 100.0)) return f;
  f.x = (short)(x * 1000 + 0.5); f.y = (short)(y * 1000 + 0.5); f.z = (short)(z * 100 + 0.5); return f; }
FaceFrame pf_said(const FaceFrame *f, float w, float h) { if (f && f->z > 0) return *f; FaceFrame r = { 500, 500, 100 }; if (h > w && h > 0) r.y = (short)(500 * w / h + 0.5f); return r; }
void pf_box(const FaceFrame *f, float w, float h, float *x0, float *y0, float *side) { float m = w < h ? w : h;
  if (!f || f->z <= 0) { *side = m; *x0 = (w - m) / 2; *y0 = 0; return; }
  *side = m * 100 / f->z; *x0 = w * f->x / 1000 - *side / 2; *y0 = h * f->y / 1000 - *side / 2; }
FaceFrame pf_move(FaceFrame f, float w, float h, int dx, int dy, int dz) { f = pf_said(&f, w, h); if (w <= 0 || h <= 0) return f;
  if (dz) { float z = f.z * (dz > 0 ? 1.06f : 1 / 1.06f); if (dz > 0 ? z < f.z + 1 : z > f.z - 1) z = (float)(f.z + dz); f.z = (short)(clampd(z, PF_FAR, PF_NEAR) + 0.5f); }
  float st = 35.0f * (w < h ? w : h) * 100 / f.z; /* (a step looks as long however close it is) */
  float sx = st / w, sy = st / h; if (sx < 1) sx = 1; if (sy < 1) sy = 1;
  f.x = (short)(clampd(f.x + dx * sx, 0, 1000) + 0.5f); f.y = (short)(clampd(f.y + dy * sy, 0, 1000) + 0.5f); return f; }

/* ---- what a link leads to ---- */
static unsigned be32(const unsigned char *b) { return (unsigned)b[0] << 24 | (unsigned)b[1] << 16 | (unsigned)b[2] << 8 | b[3]; }
int pic_kind(const unsigned char *b, size_t n) {
  if (!b || n < 16) return PIC_NONE;
  if (b[0] == 0xff && b[1] == 0xd8 && b[2] == 0xff) return PIC_STILL;
  if (!memcmp(b, "\x89PNG\r\n\x1a\n", 8)) { if (n < 24) return PIC_NONE; unsigned long long w = be32(b + 16), h = be32(b + 20); return w && h && w * h <= 16000000ull ? PIC_STILL : PIC_NONE; } /* (decoded whole, 4 bytes a dot: a TV has little memory) */
  if (!memcmp(b, "RIFF", 4) && !memcmp(b + 8, "WEBP", 4)) return n > 20 && !memcmp(b + 12, "VP8X", 4) && (b[20] & 2) ? PIC_WEBPS : PIC_STILL;
  if (!memcmp(b, "GIF87a", 6) || !memcmp(b, "GIF89a", 6)) { unsigned w = b[6] | (unsigned)b[7] << 8, h = b[8] | (unsigned)b[9] << 8; return w && h && w * h <= 2100000u ? PIC_GIF : PIC_NONE; }
  size_t i = 0; if (b[0] == 0xef && b[1] == 0xbb && b[2] == 0xbf) i = 3;
  while (i < n && (b[i] == ' ' || b[i] == '\n' || b[i] == '\r' || b[i] == '\t')) i++;
  return n - i > 14 && b[i] == '<' && (!strncasecmp((const char *)b + i, "<!doctype html", 14) || !strncasecmp((const char *)b + i, "<html", 5) || !strncasecmp((const char *)b + i, "<head", 5) || !strncasecmp((const char *)b + i, "<!--", 4)) ? PIC_PAGE : PIC_NONE; }

int pic_as_gif(const char *url, char *out, size_t cap) { size_t n = url ? strcspn(url, "?#") : 0; if (n < 6 || strncasecmp(url + n - 5, ".webp", 5)) return 0;
  int k = snprintf(out, cap, "%.*s.gif%s", (int)(n - 5), url, url + n); return k > 0 && (size_t)k < cap; }
/* an attribute's value inside one tag [t, e): its start and length, or 0 */
static size_t attr(const char *t, const char *e, const char *name, const char **v) {
  size_t k = strlen(name);
  for (const char *p = t; p + k + 2 < e; p++) { if (*p == '"' || *p == '\'') { const char *q = memchr(p + 1, *p, (size_t)(e - p - 1)); if (!q) return 0; p = q; continue; } /* (never a word inside another's value) */
    if (strncasecmp(p, name, k) || (p > t && !strchr(" \t\r\n/\"'", p[-1]))) continue;
    const char *q = p + k; while (q < e && strchr(" \t\r\n", *q)) q++; if (q >= e || *q != '=') continue;
    q++; while (q < e && strchr(" \t\r\n", *q)) q++; if (q >= e) return 0;
    if (*q == '"' || *q == '\'') { const char *z = memchr(q + 1, *q, (size_t)(e - q - 1)); if (!z) return 0; *v = q + 1; return (size_t)(z - q - 1); }
    const char *z = q; while (z < e && !strchr(" \t\r\n>", *z)) z++; *v = q; return (size_t)(z - q); }
  return 0; }
static const char *tag_end(const char *t) { char q = 0; for (; *t; t++) { if (q) { if (*t == q) q = 0; } else if (*t == '"' || *t == '\'') q = *t; else if (*t == '>') return t; } return NULL; }
int pic_page_image(const char *html, const char *base, char *out, size_t cap) {
  static const char *const N[] = { "og:image", "og:image:url", "og:image:secure_url", "twitter:image", "twitter:image:src" };
  if (!html || !out || !cap) return 0;
  out[0] = 0; int best = 99;
  for (const char *t = html; (t = strchr(t, '<')); t++) { if (strncasecmp(t, "<meta", 5) || !strchr(" \t\r\n/", t[5]) || !t[5]) continue;
    const char *e = tag_end(t), *k, *v; if (!e) break; size_t kn = attr(t + 5, e, "property", &k); if (!kn) kn = attr(t + 5, e, "name", &k);
    int w = 0; while (w < 5 && (strlen(N[w]) != kn || strncasecmp(N[w], k, kn))) w++;
    size_t vn = w < best && w < 5 ? attr(t + 5, e, "content", &v) : 0; t = e; if (!vn) continue;
    char u[PIC_URL * 2]; size_t o = 0;
    for (size_t i = 0; i < vn && o + 1 < sizeof u; ) { if (vn - i >= 5 && !strncasecmp(v + i, "&amp;", 5)) { u[o++] = '&'; i += 5; } else if (vn - i >= 5 && !strncmp(v + i, "&#38;", 5)) { u[o++] = '&'; i += 5; } else u[o++] = v[i++]; }
    u[o] = 0; char full[PIC_URL * 3]; const char *sl = base ? strstr(base, "://") : NULL; size_t host = sl ? (size_t)(sl + 3 - base) + strcspn(sl + 3, "/?#") : 0;
    if (!strncmp(u, "//", 2)) snprintf(full, sizeof full, "https:%s", u); else if (u[0] == '/' && host && host < 300) snprintf(full, sizeof full, "%.*s%s", (int)host, base, u); else snprintf(full, sizeof full, "%s", u);
    if (pic_url_ok(full) && strlen(full) < cap) { snprintf(out, cap, "%s", full); best = w; } }
  return out[0] != 0; }
