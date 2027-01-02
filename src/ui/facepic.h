/* A profile's face as it shows everywhere: its picture when it has one (a link typed on the phone; an older app also
   had characters to pick, which stay until their owner changes them; a GIF moves), else the one drawn from its seed and
   colour (ui/face.c), which also stands in when a picture won't come. */
#ifndef SB_FACEPIC_H
#define SB_FACEPIC_H
#include "ui/face.h"
#include "core/profiles.h"
#include "core/profpics.h"

/* f: how it sits in the circle (core/profpics.h), NULL: the app's own */
void facepic_draw(const char *pic, int anim, const FaceFrame *f, unsigned seed, int pal, float cx, float cy, float d, const FaceLife *life, float alpha);
void facepic_of(const Profile *p, float cx, float cy, float d, const FaceLife *life, float alpha);
void facepic_tick(void);               /* once a frame */

int  facepic_ready(const char *pic, const FaceFrame *f); /* 1: its large size is in (asked for) */

/* the picture being moved in its circle: the circle as it will be, what is left out around it darkened; 0: not in yet.
   aspect: its width over its height */
int  facepic_adjust(const char *pic, const FaceFrame *f, float cx, float cy, float d, float alpha, float *aspect);

/* a link typed on the phone: what it leads to (a page: the picture it shows for itself). The answer on the main thread:
   the picture's own address, kind PIC_STILL or PIC_GIF; PIC_NONE: not one the app can draw; PIC_FAR: it could not be opened */
#define PIC_FAR (-1)
void facepic_check(const char *url, void (*cb)(int kind, const char *url, void *ud), void *ud);
#endif
