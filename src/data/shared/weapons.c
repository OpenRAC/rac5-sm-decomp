/* Rearmed after choosing an eligible slot at random. */
s32 slot_selection_countdown[1] = {0}; /* D_L01_001F4494 */

/* Weapon code reads positional sound parameters through this pointer. */
u32 D_L01_00208BFC[1] = {0}; /* D_L01_00208BFC */

/* Firing interval selected by shot variant. */
f32 blaster_shot_intervals[2] = {
#include "data_inc/D_L01_0021CB08.inc"
};

/* Blaster activation uses the leading sample. */
u32 D_L01_0021CB20[34] = {
#include "data_inc/D_L01_0021CB20.inc"
};

/* Scales the firing direction before launch. */
f32 ryno_direction_scales[2] = {
#include "data_inc/D_L01_002260B8.inc"
};

/* Sound played with parameters from the resolved record. */
MatchSoundRef D_L16_001BE14C[1] = {0}; /* D_L16_001BE14C */

/* Resolved sound read during the object update. */
MatchSoundRef D_L16_001BE1F4[1] = {0}; /* D_L16_001BE1F4 */

/* Blaster targeting settings selected by level. */
MatchBlasterSettings mp_blaster_settings[2] = {
#include "data_inc/D_L16_001D1230.inc"
};
