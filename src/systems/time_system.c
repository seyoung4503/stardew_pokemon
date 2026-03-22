#include "time_system.h"
#include "../core/math_util.h"
#include <stdio.h>

void time_init(TimeState *ts) {
    ts->hour         = DAY_START_HOUR;
    ts->minute       = 0;
    ts->day          = 1;
    ts->season       = SEASON_SPRING;
    ts->year         = 1;
    ts->minute_timer = 0;
    ts->day_progress = 0;
    ts->is_night     = false;
    ts->day_ended    = false;
}

void time_update(TimeState *ts, f32 dt) {
    if (ts->day_ended) return;

    ts->minute_timer += dt;
    while (ts->minute_timer >= SECONDS_PER_GAME_MINUTE) {
        ts->minute_timer -= SECONDS_PER_GAME_MINUTE;
        ts->minute += 10;  /* advance in 10-min increments */
        if (ts->minute >= 60) {
            ts->minute = 0;
            ts->hour++;
        }
    }

    /* Check if day ended (2am = hour 26 in extended format) */
    if (ts->hour >= 26) {
        ts->day_ended = true;
        ts->hour = 26;
        ts->minute = 0;
    }

    /* Day progress: 0.0 at 6am, 1.0 at 2am (20 hours total) */
    i32 mins_since_6am = (ts->hour - DAY_START_HOUR) * 60 + ts->minute;
    i32 total_day_mins = 20 * 60;  /* 6am to 2am = 20 hours */
    ts->day_progress = clamp_f((f32)mins_since_6am / (f32)total_day_mins, 0.0f, 1.0f);

    ts->is_night = (ts->hour >= 20 || ts->hour < 6);
}

void time_advance_day(TimeState *ts) {
    ts->day++;
    if (ts->day > DAYS_PER_SEASON) {
        ts->day = 1;
        ts->season = (Season)((ts->season + 1) % SEASON_COUNT);
        if (ts->season == SEASON_SPRING) {
            ts->year++;
        }
    }
    ts->hour         = DAY_START_HOUR;
    ts->minute       = 0;
    ts->minute_timer = 0;
    ts->day_progress = 0;
    ts->is_night     = false;
    ts->day_ended    = false;
}

static Color lerp_color(Color a, Color b, f32 t) {
    u8 ar = (a >> 16) & 0xFF, ag = (a >> 8) & 0xFF, ab = a & 0xFF, aa = (a >> 24) & 0xFF;
    u8 br = (b >> 16) & 0xFF, bg = (b >> 8) & 0xFF, bb = b & 0xFF, ba = (b >> 24) & 0xFF;
    u8 rr = (u8)lerp_f((f32)ar, (f32)br, t);
    u8 rg = (u8)lerp_f((f32)ag, (f32)bg, t);
    u8 rb = (u8)lerp_f((f32)ab, (f32)bb, t);
    u8 ra = (u8)lerp_f((f32)aa, (f32)ba, t);
    return ((u32)ra << 24) | ((u32)rr << 16) | ((u32)rg << 8) | (u32)rb;
}

Color time_get_ambient(const TimeState *ts) {
    /* Time ranges (in day_progress 0-1):
     * 0.00 - 0.10 : dawn   (dark blue → clear)
     * 0.10 - 0.55 : day    (no tint)
     * 0.55 - 0.70 : sunset (clear → orange → dark blue)
     * 0.70 - 1.00 : night  (dark blue)
     */
    Color clear      = COLOR_RGBA(0, 0, 0, 0);
    Color dawn_dark  = COLOR_RGBA(20, 20, 60, 120);
    Color sunset_mid = COLOR_RGBA(60, 30, 10, 80);
    Color night_dark = COLOR_RGBA(10, 10, 40, 140);

    f32 p = ts->day_progress;

    if (p < 0.10f) {
        /* Dawn */
        f32 t = p / 0.10f;
        return lerp_color(dawn_dark, clear, t);
    } else if (p < 0.55f) {
        /* Full day */
        return clear;
    } else if (p < 0.625f) {
        /* Early sunset */
        f32 t = (p - 0.55f) / 0.075f;
        return lerp_color(clear, sunset_mid, t);
    } else if (p < 0.70f) {
        /* Late sunset to night */
        f32 t = (p - 0.625f) / 0.075f;
        return lerp_color(sunset_mid, night_dark, t);
    } else {
        /* Night */
        return night_dark;
    }
}

const char *time_season_name(Season s) {
    switch (s) {
        case SEASON_SPRING: return "Spring";
        case SEASON_SUMMER: return "Summer";
        case SEASON_FALL:   return "Fall";
        case SEASON_WINTER: return "Winter";
        default:            return "???";
    }
}

void time_format_clock(const TimeState *ts, char *buf, i32 buf_size) {
    i32 display_hour = ts->hour;
    /* Convert 24+ hour to 12h format */
    if (display_hour >= 24) display_hour -= 24;
    const char *ampm = (display_hour >= 12) ? "PM" : "AM";
    i32 h12 = display_hour % 12;
    if (h12 == 0) h12 = 12;
    snprintf(buf, (size_t)buf_size, "%d:%02d %s", h12, ts->minute, ampm);
}
