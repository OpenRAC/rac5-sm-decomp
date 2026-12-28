/* Passed to the effect routine on the upgrade screen. */
s32 menu_upgrade_resource[1] = {
#include "data_inc/D_L01_001F4558.inc"
};

/* Guards the timed emitter start on the upgrade screen. */
u8 upgrade_emitter_started[1] = {0}; /* D_L01_001F455C */

/* Passed by address to the upgrade preview sound routine. */
ResolvedSoundSlot upgrade_preview_sound[1] = {0}; /* D_L01_001F4564 */

/* First field shifts the frame threshold for emission. */
MenuPreviewEmitter menu_preview_emitter[1] = {
#include "data_inc/D_L01_0020D668.inc"
};

/* Leading vector passed to the preview effect. */
u32 D_L01_0020D688[68] = {
#include "data_inc/D_L01_0020D688.inc"
};
