/* Set during menu setup and checked to end timed help early. */
u8 stop_timed_help[1] = {0}; /* D_L01_00200CEC */

/* Voice odds selected when the index is six. */
s32 kalidon_voice_odds_six[1] = {
#include "data_inc/D_L03_00220FDC.inc"
};

/* Voice odds selected when the index is three. */
s32 kalidon_voice_odds_three[1] = {
#include "data_inc/D_L03_00220FE0.inc"
};

/* Indexed sets include a count and a list of names. */
u32 level_voice_line_sets[11] = {
#include "data_inc/D_L03_00221048.inc"
};

/* Delay loaded by the voice line update. */
s32 level_voice_delay[1] = {
#include "data_inc/D_L03_00221174.inc"
};
