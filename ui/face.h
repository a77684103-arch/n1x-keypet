/* Procedural 3D-ish eye renderer: pure C, no LVGL, no platform code.
   Each eye is a lit ellipsoid seen orthographically, with the pupil painted on its surface,
   plus flat 2D cuts (lid, smile) for expressions. */
#pragma once
#include <stdint.h>

typedef struct {
    float x, y;              /* center on screen, px */
    float w, h, depth;       /* ellipsoid size, px */
    float yaw, pitch, roll;  /* orientation, rad: yaw + faces right, pitch + faces down, roll + clockwise */
    float taper;             /* egg shape: + narrower at the top, -0.6..0.6 */
    float lid;               /* upper lid closure, 0..1 of the eye height */
    float tilt;              /* lid slope (px/px in the eye frame), + lower toward +x */
    float smile;             /* 0..1, lower edge cut by an arc -> ^ ^ */
    float look_x, look_y;    /* pupil direction on the ball relative to its front, rad */
    float pw, ph;            /* pupil half size, fraction of the ball radius */
    float square;            /* pupil shape: 0 round .. 1 square */
    float heart;             /* pupil morph into a heart, 0..1, also tints it to heart_color */
    float wobble, wob_t;     /* living outline: amplitude px, and its own clock in s */
    float glint;             /* white catchlights in the pupil, 0..1 */
    float spiral;            /* hypnotic spiral pupil, 0..1 */
    float veins;             /* red veins on the white, 0..1 */
    float wet;               /* tears welling up on the lower lid, 0..1 */
    float arc;               /* 0..1: smooth curved closed smile/charge arc (capsule SDF) */
    float bolt;              /* 0..1: stylized lightning bolt inside the eye */
} eye_t;

enum {
    FACE_SHAPE_DEFAULT = 0,
    FACE_SHAPE_HEARTS,
    FACE_SHAPE_STARS,
    FACE_SHAPE_ARCS,
    FACE_SHAPE_RETRO,
    FACE_SHAPE_COUNT
};

enum {
    FACE_PUPIL_DEFAULT = 0,  /* standard oval / square-ish pupil */
    FACE_PUPIL_SLIT,         /* sharp vertical cat slit */
    FACE_PUPIL_STAR,         /* 5-pointed star pupil */
    FACE_PUPIL_HEART,        /* heart pupil */
    FACE_PUPIL_SPARK,        /* 4-point star sparkle pupil */
    FACE_PUPIL_COUNT
};

enum {
    FACE_PART_NONE = 0,
    FACE_PART_DOT,           /* soft glowing orb / ember mote */
    FACE_PART_SPARK4,        /* 4-point star sparkle */
    FACE_PART_RAY,           /* tapered radial light ray */
    FACE_PART_RING,          /* expanding glowing shockwave ring */
    FACE_PART_HEART,         /* mini glowing heart */
    FACE_PART_BOLT           /* mini glowing lightning bolt */
};

typedef struct {
    uint8_t kind;            /* FACE_PART_* */
    float x, y;              /* center on screen, px */
    float size;              /* radius / half-length / ring radius, px */
    float thick;             /* stroke half-width for RING/RAY, px */
    float rot;               /* rotation angle, rad */
    float alpha;             /* 0..1 glow opacity */
    uint16_t color;          /* RGB565 (plain, unswapped) */
} face_part_t;

#define FACE_MAX_PARTS 40

typedef struct { int x1, y1, x2, y2; } face_rect_t; /* inclusive; empty when x2 < x1 */

typedef struct {
    eye_t eye[2];
    uint16_t color, pupil_color, heart_color; /* RGB565 */
    float shading;               /* strength of the soft shadow crescent on the lower right, 0 = flat */
    float blush;                 /* pink cheeks under the eyes, 0..1 */
    uint16_t blush_color, vein_color, water_color;
    uint8_t swapped;             /* buf holds byte-swapped RGB565 (the panel's order); colours above stay plain */
    uint8_t shape;               /* FACE_SHAPE_* */
    uint8_t pupil_style;         /* FACE_PUPIL_* */
    face_rect_t drawn[4];        /* render state: boxes painted last frame (eyes, cheeks) */
    float glow;                  /* transient eye halo glow boost, 0..1 */
    uint16_t glow_color;         /* RGB565 halo color (0 = use face color) */
    uint8_t part_count;          /* active particles (0..FACE_MAX_PARTS) */
    face_part_t parts[FACE_MAX_PARTS];
    face_rect_t fx_rect;         /* render state: bounding box of previous frame's glow & particles */
    uint8_t fx_valid;            /* non-zero when fx_rect holds pixels painted last frame */
} face_t;

/* Clears last frame's eyes and paints the new ones into a w*h RGB565 buffer on black.
   Returns the area that changed. */
face_rect_t face_draw(face_t *f, uint16_t *buf, int w, int h);

/* Optional: run job(ctx, y0, y1) over rows y0..y1-1 split between cores and return when all is done.
   Bands can be any split of the range; the result is the same. NULL = one core. */
/* Optional (firmware): draw a frame in the background. face_start returns at once with face_busy set; it drops to 0
   when the frame is in buf. The caller must not touch f or buf meanwhile. NULL = draw in place, synchronously. */
extern void (*face_start)(face_t *f, uint16_t *buf, int w, int h);
extern volatile int face_busy;

extern void (*face_parallel)(void (*job)(void *ctx, int y0, int y1), void *ctx, int y0, int y1);
