/* A profile's picture instead of its drawn face: how it sits in its circle, and what a link typed on the phone leads to.
   Nothing here draws or asks the network (ui/facepic.c does): text and bytes in, answers out. */
#ifndef SB_PROFPICS_H
#define SB_PROFPICS_H
#include <stddef.h>

#define PIC_URL 512       /* an address, its end included */
#define PIC_BYTES (10 * 1024 * 1024) /* the largest file taken */

/* how a picture sits in its circle: the circle's centre, in thousandths of the picture's width and height, and how much
   closer than its short side, in hundredths (100: as wide as it; less: further away, up to all of it inside); z 0: not
   said, the app's own (as wide as the short side, from the top). Whole numbers: kept, compared and sent as they are */
typedef struct { short x, y, z; } FaceFrame;
#define PF_FAR 40
#define PF_NEAR 600
void pf_box(const FaceFrame *f, float w, float h, float *x0, float *y0, float *side); /* the square of a w x h picture the circle shows; it may reach past the picture */
FaceFrame pf_said(const FaceFrame *f, float w, float h);     /* the app's own, said in numbers (one already said: as it is) */
FaceFrame pf_move(FaceFrame f, float w, float h, int dx, int dy, int dz); /* moved by steps, or closer / further: the centre stays on the picture */
FaceFrame pf_make(double x, double y, double z);            /* from parts (0..1) and times; z 0 when they are no frame */

int pic_url_ok(const char *u);                         /* http(s)://, no spaces or control characters, short enough to keep */
enum { PIC_NONE, PIC_STILL, PIC_GIF, PIC_PAGE, PIC_WEBPS }; /* WEBPS: a moving WebP, which the app does not draw */
int pic_kind(const unsigned char *b, size_t n);        /* what the bytes are: a picture the app draws, a GIF, a web page */
int pic_as_gif(const char *url, char *out, size_t cap); /* the GIF beside a moving WebP (Giphy's pages show the WebP): ".webp" at the end of its path made ".gif"; 0: no such ending */
int pic_page_image(const char *html, const char *base, char *out, size_t cap); /* the picture a page shows for itself (og:image) */
#endif
