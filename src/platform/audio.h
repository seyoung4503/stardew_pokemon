#ifndef AUDIO_H
#define AUDIO_H

/* 8-bit style sound effects using pure C + AudioToolbox */
/* All sounds are generated procedurally - no external files */

void audio_init(void);
void audio_shutdown(void);

/* Sound effects */
void audio_play_hit(void);
void audio_play_heal(void);
void audio_play_menu(void);
void audio_play_harvest(void);
void audio_play_plant(void);
void audio_play_water(void);
void audio_play_encounter(void);
void audio_play_victory(void);
void audio_play_damage(void);

#endif
