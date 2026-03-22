#ifndef TIME_SYSTEM_H
#define TIME_SYSTEM_H

#include "../core/types.h"
#include "../core/constants.h"

typedef enum {
    SEASON_SPRING = 0,
    SEASON_SUMMER,
    SEASON_FALL,
    SEASON_WINTER,
    SEASON_COUNT
} Season;

typedef struct {
    i32    hour;           /* 6-25 (wraps at 26 = 2am) */
    i32    minute;         /* 0-59 */
    i32    day;            /* 1-28 */
    Season season;
    i32    year;

    f32    minute_timer;   /* accumulates dt */
    f32    day_progress;   /* 0.0 (6am) to 1.0 (2am) for lighting */
    bool   is_night;
    bool   day_ended;      /* set true when 2am reached */
} TimeState;

void        time_init(TimeState *ts);
void        time_update(TimeState *ts, f32 dt);
void        time_advance_day(TimeState *ts);
Color       time_get_ambient(const TimeState *ts);
const char *time_season_name(Season s);
void        time_format_clock(const TimeState *ts, char *buf, i32 buf_size);

#endif
