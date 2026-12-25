/* What the board glue in main.c shares with ble.c. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

#define N1X_MAX_PRESETS 12

typedef struct {
    uint8_t used;
    uint8_t eye_shape;      /* 0=default, 1=abstract, 2=retro */
    uint8_t pupil_style;    /* 0..4 (FACE_PUPIL_*) */
    uint8_t theme;          /* 1, 3, 4, 5 */
    uint32_t eye_color;     /* 0xRRGGBB */
    uint32_t pupil_color;   /* 0xRRGGBB */
    uint32_t ui_color;      /* 0xRRGGBB */
    uint32_t clock_color;   /* 0xRRGGBB */
    uint32_t eye_color_r;   /* 0xRRGGBB */
    uint32_t pupil_color_r; /* 0xRRGGBB */
    uint16_t flags;         /* bit0=emotionPupils, 1=autoPupil, 2=eyeGlow, 3=hetero, 4=pupilRnd, 5=moodRnd, 6=lookRnd, 7=toycodeMoods, 8=toycodeBlack, 9=absGlitch */
    uint8_t highlight;      /* 0=none, 1=classic, 2=anime, 3=star */
    uint8_t blink_int_x2;   /* 2..30 (1.0..15.0 s) */
    uint8_t blink_spd_x10;  /* 5..20 (0.5..2.0x) */
    uint8_t eye_size_pct;   /* 70..130 */
    uint8_t eye_gap_pct;    /* 70..135 */
    uint8_t pupil_scale_pct;/* 55..150 */
    uint8_t pupil_int;      /* 1..30 */
    uint8_t mood_int;       /* 1..30 */
    uint8_t look_int;       /* 1..30 */
    uint8_t abs_mini;       /* 0..28 */
    uint8_t abs_spd_x10;    /* 3..30 */
    char toycode[24];
    char id[28];
    char name[48];
} n1x_preset_t;

void ui_lock(void);   /* LVGL is not thread-safe: every touch of the UI from another task goes inside */
void ui_unlock(void);
extern int tz_min;    /* local time zone, minutes east of UTC; the iPhone sets it */

void ble_start(void); /* the iPhone link: ANCS notifications and calls, AMS music, CTS time */
void ble_quiet(bool quiet); /* every link down and no advertising (saving energy while asleep); false: back on air */
void batlog_dump(void (*out)(const char *)); /* the battery log as "@B seq uptime_s mV % flags lit%" rows, then "@B end" */
void batlog_clear(void);

void debug_start(void);
void settings_save(void);       /* power, features, brightness, privacy into NVS */
void settings_bright(int pct);  /* the panel's full brightness, 10..100 */
int settings_brightness(void);
const n1x_preset_t *presets_get(int idx);
int presets_active(void);
bool presets_set(int idx, const n1x_preset_t *p);
bool presets_del(int idx);
void presets_clear(void);
bool presets_apply(int idx);
void debug_line(char *line);              /* a command line from the BLE debug link (queued for the debug task) */
bool ble_debug_on(void);
void ble_debug_send(const char *s, int n); /* to the BLE debug page */
 /* the USB debug link: status out, commands in (tools/pipdebug.py) */
