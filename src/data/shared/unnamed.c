/* Returns a word indexed from one after checking the index. */
s32 D_L01_001EF188[8] = {
#include "data_inc/D_L01_001EF188.inc"
};

/* Looks up a signed word in rows of four and clamps the row. */
s32 D_L01_001EF1A8[] = {
#include "data_inc/D_L01_001EF1A8.inc"
};

/* Setup resolves six sound signatures and the accessor returns the indexed pointer. */
ResolvedSoundSlot level_sound_slots[6] = {0}; /* D_L01_001EF228 */

/* Set after the one time setup calls. */
u8 level_setup_done[1] = {0}; /* D_L01_001EF240 */

u8 D_L01_001EF241[7] = {0}; /* D_L01_001EF241 */

/* Camera reset marks this many slots active. */
u32 camera_active_slot_count[2] = {
#include "data_inc/D_L01_001EF24C.inc"
};

/* Limits the number of angles tried by the camera search. */
s32 camera_search_limit[1] = {
#include "data_inc/D_L01_001EF258.inc"
};

/* The leading float sets the angular step in radians for alternating camera probes. */
CameraSearchSettings camera_search_angle_step[1] = {
#include "data_inc/D_L01_001EF25C.inc"
};

u8 D_L01_001EF2AD[7] = {0}; /* D_L01_001EF2AD */

/* Extra argument passed with the primary handle after the slot loop. */
u32 D_L01_001EF2B4[1] = {
#include "data_inc/D_L01_001EF2B4.inc"
};

/* Controls the extra copy when restoring staged records. */
u8 restore_extra_data[1] = {
#include "data_inc/D_L01_001EF2B8.inc"
};

u8 D_L01_001EF2B9[7] = {0}; /* D_L01_001EF2B9 */

/* Readiness flag for the notification sequence. */
u8 notification_ready[1] = {0}; /* D_L01_001EF408 */

u8 D_L01_001EF40F[1] = {0}; /* D_L01_001EF40F */

/* Blocks repeated entry into multiplayer setup. */
u8 multiplayer_setup_started[1] = {0}; /* D_L01_001EF41D */

/* Step of the notification toggle sequence. */
u16 notification_step[1] = {0}; /* D_L01_001EF41E */

/* Phase of the notification toggle sequence. */
u32 notification_phase[1] = {0}; /* D_L01_001EF420 */

u32 D_L01_001EF428[1] = {0}; /* D_L01_001EF428 */

u32 D_L01_001EF458[4] = {
#include "data_inc/D_L01_001EF458.inc"
};

u32 D_L01_001EF468[1] = {
#include "data_inc/D_L01_001EF468.inc"
};

u32 D_L01_001EF46C[1] = {0}; /* D_L01_001EF46C */

u32 D_L01_001EF470[4] = {
#include "data_inc/D_L01_001EF470.inc"
};

u32 D_L01_001EF480[1] = {
#include "data_inc/D_L01_001EF480.inc"
};

u32 D_L01_001EF484[1] = {0}; /* D_L01_001EF484 */

u32 D_L01_001EF488[4] = {
#include "data_inc/D_L01_001EF488.inc"
};

u32 D_L01_001EF498[4] = {
#include "data_inc/D_L01_001EF498.inc"
};

u32 D_L01_001EF4A8[1] = {
#include "data_inc/D_L01_001EF4A8.inc"
};

u32 D_L01_001EF4AC[1] = {
#include "data_inc/D_L01_001EF4AC.inc"
};

u32 D_L01_001EF4B0[2] = {0}; /* D_L01_001EF4B0 */

u32 D_L01_001EF4B8[4] = {
#include "data_inc/D_L01_001EF4B8.inc"
};

u32 D_L01_001EF4C8[1] = {
#include "data_inc/D_L01_001EF4C8.inc"
};

u32 D_L01_001EF4CC[1] = {0}; /* D_L01_001EF4CC */

u32 D_L01_001EF4D0[4] = {
#include "data_inc/D_L01_001EF4D0.inc"
};

u32 D_L01_001EF4E0[1] = {
#include "data_inc/D_L01_001EF4E0.inc"
};

u32 D_L01_001EF4E4[1] = {0}; /* D_L01_001EF4E4 */

u32 D_L01_001EF4E8[4] = {
#include "data_inc/D_L01_001EF4E8.inc"
};

u32 D_L01_001EF4F8[1] = {
#include "data_inc/D_L01_001EF4F8.inc"
};

u32 D_L01_001EF4FC[1] = {0}; /* D_L01_001EF4FC */

u32 D_L01_001EF500[4] = {
#include "data_inc/D_L01_001EF500.inc"
};

u32 D_L01_001EF510[1] = {
#include "data_inc/D_L01_001EF510.inc"
};

u32 D_L01_001EF514[1] = {0}; /* D_L01_001EF514 */

u32 D_L01_001EF518[4] = {
#include "data_inc/D_L01_001EF518.inc"
};

u32 D_L01_001EF528[1] = {
#include "data_inc/D_L01_001EF528.inc"
};

u32 D_L01_001EF52C[5] = {0}; /* D_L01_001EF52C */

u32 D_L01_001EF540[11] = {
#include "data_inc/D_L01_001EF540.inc"
};

u32 D_L01_001EF56C[1] = {
#include "data_inc/D_L01_001EF56C.inc"
};

u32 D_L01_001EF570[15] = {
#include "data_inc/D_L01_001EF570.inc"
};

u32 D_L01_001EF5AC[1] = {
#include "data_inc/D_L01_001EF5AC.inc"
};

u32 D_L01_001EF5B0[15] = {
#include "data_inc/D_L01_001EF5B0.inc"
};

u32 D_L01_001EF5EC[1] = {
#include "data_inc/D_L01_001EF5EC.inc"
};

u32 D_L01_001EF5F0[15] = {
#include "data_inc/D_L01_001EF5F0.inc"
};

u32 D_L01_001EF62C[1] = {
#include "data_inc/D_L01_001EF62C.inc"
};

u32 D_L01_001EF630[15] = {
#include "data_inc/D_L01_001EF630.inc"
};

u32 D_L01_001EF66C[1] = {
#include "data_inc/D_L01_001EF66C.inc"
};

u32 D_L01_001EF670[15] = {
#include "data_inc/D_L01_001EF670.inc"
};

u32 D_L01_001EF6AC[1] = {
#include "data_inc/D_L01_001EF6AC.inc"
};

u32 D_L01_001EF6B0[15] = {
#include "data_inc/D_L01_001EF6B0.inc"
};

u32 D_L01_001EF6EC[1] = {
#include "data_inc/D_L01_001EF6EC.inc"
};

u32 D_L01_001EF6F0[15] = {
#include "data_inc/D_L01_001EF6F0.inc"
};

u32 D_L01_001EF72C[1] = {
#include "data_inc/D_L01_001EF72C.inc"
};

u32 D_L01_001EF730[4] = {
#include "data_inc/D_L01_001EF730.inc"
};

u32 D_L01_001EF740[4] = {
#include "data_inc/D_L01_001EF740.inc"
};

u32 D_L01_001EF750[1] = {
#include "data_inc/D_L01_001EF750.inc"
};

u32 D_L01_001EF754[1] = {0}; /* D_L01_001EF754 */

u32 D_L01_001EF758[4] = {
#include "data_inc/D_L01_001EF758.inc"
};

u32 D_L01_001EF768[4] = {
#include "data_inc/D_L01_001EF768.inc"
};

u32 D_L01_001EF778[1] = {
#include "data_inc/D_L01_001EF778.inc"
};

u32 D_L01_001EF77C[1] = {
#include "data_inc/D_L01_001EF77C.inc"
};

u32 D_L01_001EF780[2] = {0}; /* D_L01_001EF780 */

u32 D_L01_001EF788[4] = {
#include "data_inc/D_L01_001EF788.inc"
};

u32 D_L01_001EF798[4] = {
#include "data_inc/D_L01_001EF798.inc"
};

u32 D_L01_001EF7A8[1] = {
#include "data_inc/D_L01_001EF7A8.inc"
};

u32 D_L01_001EF7AC[1] = {
#include "data_inc/D_L01_001EF7AC.inc"
};

u32 D_L01_001EF7B0[2] = {0}; /* D_L01_001EF7B0 */

u32 D_L01_001EF7B8[4] = {
#include "data_inc/D_L01_001EF7B8.inc"
};

u32 D_L01_001EF7C8[1] = {
#include "data_inc/D_L01_001EF7C8.inc"
};

u32 D_L01_001EF7CC[1] = {0}; /* D_L01_001EF7CC */

u32 D_L01_001EF7D0[4] = {
#include "data_inc/D_L01_001EF7D0.inc"
};

u32 D_L01_001EF7E0[1] = {
#include "data_inc/D_L01_001EF7E0.inc"
};

u32 D_L01_001EF7E4[1] = {0}; /* D_L01_001EF7E4 */

u32 D_L01_001EF7E8[4] = {
#include "data_inc/D_L01_001EF7E8.inc"
};

u32 D_L01_001EF7F8[1] = {
#include "data_inc/D_L01_001EF7F8.inc"
};

u32 D_L01_001EF7FC[1] = {0}; /* D_L01_001EF7FC */

u32 D_L01_001EF800[4] = {
#include "data_inc/D_L01_001EF800.inc"
};

u32 D_L01_001EF810[1] = {
#include "data_inc/D_L01_001EF810.inc"
};

u32 D_L01_001EF814[1] = {0}; /* D_L01_001EF814 */

u32 D_L01_001EF818[4] = {
#include "data_inc/D_L01_001EF818.inc"
};

u32 D_L01_001EF828[1] = {
#include "data_inc/D_L01_001EF828.inc"
};

u32 D_L01_001EF82C[5] = {0}; /* D_L01_001EF82C */

u32 D_L01_001EF840[11] = {
#include "data_inc/D_L01_001EF840.inc"
};

u32 D_L01_001EF86C[1] = {
#include "data_inc/D_L01_001EF86C.inc"
};

u32 D_L01_001EF870[15] = {
#include "data_inc/D_L01_001EF870.inc"
};

u32 D_L01_001EF8AC[1] = {
#include "data_inc/D_L01_001EF8AC.inc"
};

u32 D_L01_001EF8B0[15] = {
#include "data_inc/D_L01_001EF8B0.inc"
};

u32 D_L01_001EF8EC[1] = {
#include "data_inc/D_L01_001EF8EC.inc"
};

u32 D_L01_001EF8F0[15] = {
#include "data_inc/D_L01_001EF8F0.inc"
};

u32 D_L01_001EF92C[1] = {
#include "data_inc/D_L01_001EF92C.inc"
};

u32 D_L01_001EF930[15] = {
#include "data_inc/D_L01_001EF930.inc"
};

u32 D_L01_001EF96C[1] = {
#include "data_inc/D_L01_001EF96C.inc"
};

u32 D_L01_001EF970[15] = {
#include "data_inc/D_L01_001EF970.inc"
};

u32 D_L01_001EF9AC[1] = {
#include "data_inc/D_L01_001EF9AC.inc"
};

u32 D_L01_001EF9B0[15] = {
#include "data_inc/D_L01_001EF9B0.inc"
};

u32 D_L01_001EF9EC[1] = {
#include "data_inc/D_L01_001EF9EC.inc"
};

u32 D_L01_001EF9F0[15] = {
#include "data_inc/D_L01_001EF9F0.inc"
};

u32 D_L01_001EFA2C[1] = {
#include "data_inc/D_L01_001EFA2C.inc"
};

u32 D_L01_001EFA30[4] = {
#include "data_inc/D_L01_001EFA30.inc"
};

u32 D_L01_001EFA40[4] = {
#include "data_inc/D_L01_001EFA40.inc"
};

u32 D_L01_001EFA50[1] = {
#include "data_inc/D_L01_001EFA50.inc"
};

u32 D_L01_001EFA54[1] = {0}; /* D_L01_001EFA54 */

u32 D_L01_001EFA58[4] = {
#include "data_inc/D_L01_001EFA58.inc"
};

u32 D_L01_001EFA68[1] = {
#include "data_inc/D_L01_001EFA68.inc"
};

u32 D_L01_001EFA6C[1] = {0}; /* D_L01_001EFA6C */

u32 D_L01_001EFA70[4] = {
#include "data_inc/D_L01_001EFA70.inc"
};

u32 D_L01_001EFA80[4] = {
#include "data_inc/D_L01_001EFA80.inc"
};

u32 D_L01_001EFA90[4] = {
#include "data_inc/D_L01_001EFA90.inc"
};

u32 D_L01_001EFAA0[4] = {
#include "data_inc/D_L01_001EFAA0.inc"
};

u32 D_L01_001EFAB0[1] = {
#include "data_inc/D_L01_001EFAB0.inc"
};

u32 D_L01_001EFAB4[1] = {
#include "data_inc/D_L01_001EFAB4.inc"
};

u32 D_L01_001EFAB8[1] = {
#include "data_inc/D_L01_001EFAB8.inc"
};

u32 D_L01_001EFABC[1] = {
#include "data_inc/D_L01_001EFABC.inc"
};

u32 D_L01_001EFAC0[2] = {0}; /* D_L01_001EFAC0 */

u32 D_L01_001EFAC8[4] = {
#include "data_inc/D_L01_001EFAC8.inc"
};

u32 D_L01_001EFAD8[1] = {
#include "data_inc/D_L01_001EFAD8.inc"
};

u32 D_L01_001EFADC[1] = {0}; /* D_L01_001EFADC */

u32 D_L01_001EFAE0[4] = {
#include "data_inc/D_L01_001EFAE0.inc"
};

u32 D_L01_001EFAF0[1] = {
#include "data_inc/D_L01_001EFAF0.inc"
};

u32 D_L01_001EFAF4[1] = {0}; /* D_L01_001EFAF4 */

u32 D_L01_001EFAF8[4] = {
#include "data_inc/D_L01_001EFAF8.inc"
};

u32 D_L01_001EFB08[1] = {
#include "data_inc/D_L01_001EFB08.inc"
};

u32 D_L01_001EFB0C[1] = {0}; /* D_L01_001EFB0C */

u32 D_L01_001EFB10[4] = {
#include "data_inc/D_L01_001EFB10.inc"
};

u32 D_L01_001EFB20[1] = {
#include "data_inc/D_L01_001EFB20.inc"
};

u32 D_L01_001EFB24[1] = {0}; /* D_L01_001EFB24 */

u32 D_L01_001EFB28[4] = {
#include "data_inc/D_L01_001EFB28.inc"
};

u32 D_L01_001EFB38[1] = {
#include "data_inc/D_L01_001EFB38.inc"
};

u32 D_L01_001EFB3C[1] = {0}; /* D_L01_001EFB3C */

u32 D_L01_001EFB40[4] = {
#include "data_inc/D_L01_001EFB40.inc"
};

u32 D_L01_001EFB50[1] = {
#include "data_inc/D_L01_001EFB50.inc"
};

u32 D_L01_001EFB54[3] = {0}; /* D_L01_001EFB54 */

u32 D_L01_001EFB60[27] = {
#include "data_inc/D_L01_001EFB60.inc"
};

u32 D_L01_001EFBCC[1] = {
#include "data_inc/D_L01_001EFBCC.inc"
};

u32 D_L01_001EFBD0[15] = {
#include "data_inc/D_L01_001EFBD0.inc"
};

u32 D_L01_001EFC0C[1] = {
#include "data_inc/D_L01_001EFC0C.inc"
};

u32 D_L01_001EFC10[15] = {
#include "data_inc/D_L01_001EFC10.inc"
};

u32 D_L01_001EFC4C[1] = {
#include "data_inc/D_L01_001EFC4C.inc"
};

u32 D_L01_001EFC50[15] = {
#include "data_inc/D_L01_001EFC50.inc"
};

u32 D_L01_001EFC8C[1] = {
#include "data_inc/D_L01_001EFC8C.inc"
};

u32 D_L01_001EFC90[15] = {
#include "data_inc/D_L01_001EFC90.inc"
};

u32 D_L01_001EFCCC[1] = {
#include "data_inc/D_L01_001EFCCC.inc"
};

u32 D_L01_001EFCD0[15] = {
#include "data_inc/D_L01_001EFCD0.inc"
};

u32 D_L01_001EFD0C[1] = {
#include "data_inc/D_L01_001EFD0C.inc"
};

u32 D_L01_001EFD10[15] = {
#include "data_inc/D_L01_001EFD10.inc"
};

u32 D_L01_001EFD4C[1] = {
#include "data_inc/D_L01_001EFD4C.inc"
};

u32 D_L01_001EFD50[15] = {
#include "data_inc/D_L01_001EFD50.inc"
};

u32 D_L01_001EFD8C[1] = {
#include "data_inc/D_L01_001EFD8C.inc"
};

u32 D_L01_001EFD90[15] = {
#include "data_inc/D_L01_001EFD90.inc"
};

u32 D_L01_001EFDCC[1] = {
#include "data_inc/D_L01_001EFDCC.inc"
};

u32 D_L01_001EFDD0[15] = {
#include "data_inc/D_L01_001EFDD0.inc"
};

u32 D_L01_001EFE0C[1] = {
#include "data_inc/D_L01_001EFE0C.inc"
};

u32 D_L01_001EFE10[4] = {
#include "data_inc/D_L01_001EFE10.inc"
};

u32 D_L01_001EFE20[4] = {
#include "data_inc/D_L01_001EFE20.inc"
};

u32 D_L01_001EFE30[4] = {
#include "data_inc/D_L01_001EFE30.inc"
};

u32 D_L01_001EFE40[1] = {
#include "data_inc/D_L01_001EFE40.inc"
};

u32 D_L01_001EFE44[1] = {
#include "data_inc/D_L01_001EFE44.inc"
};

u32 D_L01_001EFE48[2] = {0}; /* D_L01_001EFE48 */

u32 D_L01_001EFE50[4] = {
#include "data_inc/D_L01_001EFE50.inc"
};

u32 D_L01_001EFE60[1] = {
#include "data_inc/D_L01_001EFE60.inc"
};

u32 D_L01_001EFE64[1] = {0}; /* D_L01_001EFE64 */

u32 D_L01_001EFE68[4] = {
#include "data_inc/D_L01_001EFE68.inc"
};

u32 D_L01_001EFE78[1] = {
#include "data_inc/D_L01_001EFE78.inc"
};

u32 D_L01_001EFE7C[1] = {0}; /* D_L01_001EFE7C */

u32 D_L01_001EFE80[4] = {
#include "data_inc/D_L01_001EFE80.inc"
};

u32 D_L01_001EFE90[4] = {
#include "data_inc/D_L01_001EFE90.inc"
};

u32 D_L01_001EFEA0[1] = {
#include "data_inc/D_L01_001EFEA0.inc"
};

u32 D_L01_001EFEA4[1] = {
#include "data_inc/D_L01_001EFEA4.inc"
};

u32 D_L01_001EFEA8[2] = {0}; /* D_L01_001EFEA8 */

u32 D_L01_001EFEB0[4] = {
#include "data_inc/D_L01_001EFEB0.inc"
};

u32 D_L01_001EFEC0[1] = {
#include "data_inc/D_L01_001EFEC0.inc"
};

u32 D_L01_001EFEC4[7] = {0}; /* D_L01_001EFEC4 */

u32 D_L01_001EFEE0[11] = {
#include "data_inc/D_L01_001EFEE0.inc"
};

u32 D_L01_001EFF0C[1] = {
#include "data_inc/D_L01_001EFF0C.inc"
};

u32 D_L01_001EFF10[15] = {
#include "data_inc/D_L01_001EFF10.inc"
};

u32 D_L01_001EFF4C[1] = {
#include "data_inc/D_L01_001EFF4C.inc"
};

u32 D_L01_001EFF50[15] = {
#include "data_inc/D_L01_001EFF50.inc"
};

u32 D_L01_001EFF8C[1] = {
#include "data_inc/D_L01_001EFF8C.inc"
};

u32 D_L01_001EFF90[15] = {
#include "data_inc/D_L01_001EFF90.inc"
};

u32 D_L01_001EFFCC[1] = {
#include "data_inc/D_L01_001EFFCC.inc"
};

u32 D_L01_001EFFD0[15] = {
#include "data_inc/D_L01_001EFFD0.inc"
};

u32 D_L01_001F000C[1] = {
#include "data_inc/D_L01_001F000C.inc"
};

u32 D_L01_001F0010[15] = {
#include "data_inc/D_L01_001F0010.inc"
};

u32 D_L01_001F004C[1] = {
#include "data_inc/D_L01_001F004C.inc"
};

u32 D_L01_001F0050[4] = {
#include "data_inc/D_L01_001F0050.inc"
};

u32 D_L01_001F0060[4] = {
#include "data_inc/D_L01_001F0060.inc"
};

u32 D_L01_001F0070[1] = {
#include "data_inc/D_L01_001F0070.inc"
};

u32 D_L01_001F0074[1] = {0}; /* D_L01_001F0074 */

u32 D_L01_001F0078[4] = {
#include "data_inc/D_L01_001F0078.inc"
};

u32 D_L01_001F0088[4] = {
#include "data_inc/D_L01_001F0088.inc"
};

u32 D_L01_001F0098[1] = {
#include "data_inc/D_L01_001F0098.inc"
};

u32 D_L01_001F009C[1] = {
#include "data_inc/D_L01_001F009C.inc"
};

u32 D_L01_001F00A0[2] = {0}; /* D_L01_001F00A0 */

u32 D_L01_001F00A8[4] = {
#include "data_inc/D_L01_001F00A8.inc"
};

u32 D_L01_001F00B8[1] = {
#include "data_inc/D_L01_001F00B8.inc"
};

u32 D_L01_001F00BC[1] = {0}; /* D_L01_001F00BC */

u32 D_L01_001F00C0[4] = {
#include "data_inc/D_L01_001F00C0.inc"
};

u32 D_L01_001F00D0[1] = {
#include "data_inc/D_L01_001F00D0.inc"
};

u32 D_L01_001F00D4[1] = {0}; /* D_L01_001F00D4 */

u32 D_L01_001F00D8[4] = {
#include "data_inc/D_L01_001F00D8.inc"
};

u32 D_L01_001F00E8[1] = {
#include "data_inc/D_L01_001F00E8.inc"
};

u32 D_L01_001F00EC[5] = {0}; /* D_L01_001F00EC */

u32 D_L01_001F0100[11] = {
#include "data_inc/D_L01_001F0100.inc"
};

u32 D_L01_001F012C[1] = {
#include "data_inc/D_L01_001F012C.inc"
};

u32 D_L01_001F0130[15] = {
#include "data_inc/D_L01_001F0130.inc"
};

u32 D_L01_001F016C[1] = {
#include "data_inc/D_L01_001F016C.inc"
};

u32 D_L01_001F0170[15] = {
#include "data_inc/D_L01_001F0170.inc"
};

u32 D_L01_001F01AC[1] = {
#include "data_inc/D_L01_001F01AC.inc"
};

u32 D_L01_001F01B0[15] = {
#include "data_inc/D_L01_001F01B0.inc"
};

u32 D_L01_001F01EC[1] = {
#include "data_inc/D_L01_001F01EC.inc"
};

u32 D_L01_001F01F0[15] = {
#include "data_inc/D_L01_001F01F0.inc"
};

u32 D_L01_001F022C[1] = {
#include "data_inc/D_L01_001F022C.inc"
};

u32 D_L01_001F0230[4] = {
#include "data_inc/D_L01_001F0230.inc"
};

u32 D_L01_001F0240[4] = {
#include "data_inc/D_L01_001F0240.inc"
};

u32 D_L01_001F0250[1] = {
#include "data_inc/D_L01_001F0250.inc"
};

u32 D_L01_001F0254[7] = {
#include "data_inc/D_L01_001F0254.inc"
};

u32 D_L01_001F0270[4] = {
#include "data_inc/D_L01_001F0270.inc"
};

u32 D_L01_001F0280[1] = {
#include "data_inc/D_L01_001F0280.inc"
};

u32 D_L01_001F0284[1] = {0}; /* D_L01_001F0284 */

u32 D_L01_001F0288[4] = {
#include "data_inc/D_L01_001F0288.inc"
};

u32 D_L01_001F0298[1] = {
#include "data_inc/D_L01_001F0298.inc"
};

u32 D_L01_001F029C[1] = {0}; /* D_L01_001F029C */

u32 D_L01_001F02A0[4] = {
#include "data_inc/D_L01_001F02A0.inc"
};

u32 D_L01_001F02B0[1] = {
#include "data_inc/D_L01_001F02B0.inc"
};

u32 D_L01_001F02B4[1] = {0}; /* D_L01_001F02B4 */

u32 D_L01_001F02B8[4] = {
#include "data_inc/D_L01_001F02B8.inc"
};

u32 D_L01_001F02C8[1] = {
#include "data_inc/D_L01_001F02C8.inc"
};

u32 D_L01_001F02CC[5] = {0}; /* D_L01_001F02CC */

u32 D_L01_001F02E0[11] = {
#include "data_inc/D_L01_001F02E0.inc"
};

u32 D_L01_001F030C[1] = {
#include "data_inc/D_L01_001F030C.inc"
};

u32 D_L01_001F0310[47] = {
#include "data_inc/D_L01_001F0310.inc"
};

u32 D_L01_001F03CC[1] = {
#include "data_inc/D_L01_001F03CC.inc"
};

u32 D_L01_001F03D0[15] = {
#include "data_inc/D_L01_001F03D0.inc"
};

u32 D_L01_001F040C[1] = {
#include "data_inc/D_L01_001F040C.inc"
};

u32 D_L01_001F0410[15] = {
#include "data_inc/D_L01_001F0410.inc"
};

u32 D_L01_001F044C[1] = {
#include "data_inc/D_L01_001F044C.inc"
};

u32 D_L01_001F0450[15] = {
#include "data_inc/D_L01_001F0450.inc"
};

u32 D_L01_001F048C[1] = {
#include "data_inc/D_L01_001F048C.inc"
};

u32 D_L01_001F0490[4] = {
#include "data_inc/D_L01_001F0490.inc"
};

u32 D_L01_001F04A0[4] = {
#include "data_inc/D_L01_001F04A0.inc"
};

u32 D_L01_001F04C0[4] = {
#include "data_inc/D_L01_001F04C0.inc"
};

u32 D_L01_001F04D0[1] = {
#include "data_inc/D_L01_001F04D0.inc"
};

u32 D_L01_001F04D4[1] = {
#include "data_inc/D_L01_001F04D4.inc"
};

u32 D_L01_001F04D8[1] = {
#include "data_inc/D_L01_001F04D8.inc"
};

u32 D_L01_001F04DC[1] = {0}; /* D_L01_001F04DC */

u32 D_L01_001F04E0[4] = {
#include "data_inc/D_L01_001F04E0.inc"
};

u32 D_L01_001F04F0[4] = {
#include "data_inc/D_L01_001F04F0.inc"
};

u32 D_L01_001F0500[4] = {
#include "data_inc/D_L01_001F0500.inc"
};

u32 D_L01_001F0510[1] = {
#include "data_inc/D_L01_001F0510.inc"
};

u32 D_L01_001F0514[1] = {
#include "data_inc/D_L01_001F0514.inc"
};

u32 D_L01_001F0518[1] = {
#include "data_inc/D_L01_001F0518.inc"
};

u32 D_L01_001F051C[1] = {0}; /* D_L01_001F051C */

u32 D_L01_001F0520[4] = {
#include "data_inc/D_L01_001F0520.inc"
};

u32 D_L01_001F0530[1] = {
#include "data_inc/D_L01_001F0530.inc"
};

u32 D_L01_001F0534[1] = {0}; /* D_L01_001F0534 */

u32 D_L01_001F0538[4] = {
#include "data_inc/D_L01_001F0538.inc"
};

u32 D_L01_001F0548[1] = {
#include "data_inc/D_L01_001F0548.inc"
};

u32 D_L01_001F054C[1] = {0}; /* D_L01_001F054C */

u32 D_L01_001F0550[4] = {
#include "data_inc/D_L01_001F0550.inc"
};

u32 D_L01_001F0560[1] = {
#include "data_inc/D_L01_001F0560.inc"
};

u32 D_L01_001F0564[1] = {0}; /* D_L01_001F0564 */

u32 D_L01_001F0568[4] = {
#include "data_inc/D_L01_001F0568.inc"
};

u32 D_L01_001F0578[1] = {
#include "data_inc/D_L01_001F0578.inc"
};

u32 D_L01_001F057C[1] = {0}; /* D_L01_001F057C */

u32 D_L01_001F0580[4] = {
#include "data_inc/D_L01_001F0580.inc"
};

u32 D_L01_001F0590[1] = {
#include "data_inc/D_L01_001F0590.inc"
};

u32 D_L01_001F0594[3] = {0}; /* D_L01_001F0594 */

u32 D_L01_001F05A0[43] = {
#include "data_inc/D_L01_001F05A0.inc"
};

u32 D_L01_001F064C[1] = {
#include "data_inc/D_L01_001F064C.inc"
};

u32 D_L01_001F0650[15] = {
#include "data_inc/D_L01_001F0650.inc"
};

u32 D_L01_001F068C[1] = {
#include "data_inc/D_L01_001F068C.inc"
};

u32 D_L01_001F0690[15] = {
#include "data_inc/D_L01_001F0690.inc"
};

u32 D_L01_001F06CC[1] = {
#include "data_inc/D_L01_001F06CC.inc"
};

u32 D_L01_001F06D0[15] = {
#include "data_inc/D_L01_001F06D0.inc"
};

u32 D_L01_001F070C[1] = {
#include "data_inc/D_L01_001F070C.inc"
};

u32 D_L01_001F0710[15] = {
#include "data_inc/D_L01_001F0710.inc"
};

u32 D_L01_001F074C[1] = {
#include "data_inc/D_L01_001F074C.inc"
};

u32 D_L01_001F0750[15] = {
#include "data_inc/D_L01_001F0750.inc"
};

u32 D_L01_001F078C[1] = {
#include "data_inc/D_L01_001F078C.inc"
};

u32 D_L01_001F0790[15] = {
#include "data_inc/D_L01_001F0790.inc"
};

u32 D_L01_001F07CC[1] = {
#include "data_inc/D_L01_001F07CC.inc"
};

u32 D_L01_001F07D0[4] = {
#include "data_inc/D_L01_001F07D0.inc"
};

u32 D_L01_001F07E0[4] = {
#include "data_inc/D_L01_001F07E0.inc"
};

u32 D_L01_001F07F0[1] = {
#include "data_inc/D_L01_001F07F0.inc"
};

u32 D_L01_001F07F4[1] = {0}; /* D_L01_001F07F4 */

u32 D_L01_001F07F8[4] = {
#include "data_inc/D_L01_001F07F8.inc"
};

u32 D_L01_001F0808[4] = {
#include "data_inc/D_L01_001F0808.inc"
};

u32 D_L01_001F0818[1] = {
#include "data_inc/D_L01_001F0818.inc"
};

u32 D_L01_001F081C[1] = {
#include "data_inc/D_L01_001F081C.inc"
};

u32 D_L01_001F0820[2] = {0}; /* D_L01_001F0820 */

u32 D_L01_001F0828[4] = {
#include "data_inc/D_L01_001F0828.inc"
};

u32 D_L01_001F0838[1] = {
#include "data_inc/D_L01_001F0838.inc"
};

u32 D_L01_001F083C[1] = {0}; /* D_L01_001F083C */

u32 D_L01_001F0840[4] = {
#include "data_inc/D_L01_001F0840.inc"
};

u32 D_L01_001F0850[1] = {
#include "data_inc/D_L01_001F0850.inc"
};

u32 D_L01_001F0854[1] = {0}; /* D_L01_001F0854 */

u32 D_L01_001F0858[4] = {
#include "data_inc/D_L01_001F0858.inc"
};

u32 D_L01_001F0868[1] = {
#include "data_inc/D_L01_001F0868.inc"
};

u32 D_L01_001F086C[1] = {0}; /* D_L01_001F086C */

u32 D_L01_001F0870[4] = {
#include "data_inc/D_L01_001F0870.inc"
};

u32 D_L01_001F0880[1] = {
#include "data_inc/D_L01_001F0880.inc"
};

u32 D_L01_001F0884[7] = {0}; /* D_L01_001F0884 */

u32 D_L01_001F08A0[11] = {
#include "data_inc/D_L01_001F08A0.inc"
};

u32 D_L01_001F08CC[1] = {
#include "data_inc/D_L01_001F08CC.inc"
};

u32 D_L01_001F08D0[47] = {
#include "data_inc/D_L01_001F08D0.inc"
};

u32 D_L01_001F098C[1] = {
#include "data_inc/D_L01_001F098C.inc"
};

u32 D_L01_001F0990[15] = {
#include "data_inc/D_L01_001F0990.inc"
};

u32 D_L01_001F09CC[1] = {
#include "data_inc/D_L01_001F09CC.inc"
};

u32 D_L01_001F09D0[15] = {
#include "data_inc/D_L01_001F09D0.inc"
};

u32 D_L01_001F0A0C[1] = {
#include "data_inc/D_L01_001F0A0C.inc"
};

u32 D_L01_001F0A10[15] = {
#include "data_inc/D_L01_001F0A10.inc"
};

u32 D_L01_001F0A4C[1] = {
#include "data_inc/D_L01_001F0A4C.inc"
};

u32 D_L01_001F0A50[15] = {
#include "data_inc/D_L01_001F0A50.inc"
};

u32 D_L01_001F0A8C[1] = {
#include "data_inc/D_L01_001F0A8C.inc"
};

u32 D_L01_001F0A90[4] = {
#include "data_inc/D_L01_001F0A90.inc"
};

u32 D_L01_001F0AA0[4] = {
#include "data_inc/D_L01_001F0AA0.inc"
};

u32 D_L01_001F0AB0[1] = {
#include "data_inc/D_L01_001F0AB0.inc"
};

u32 D_L01_001F0AB4[1] = {0}; /* D_L01_001F0AB4 */

u32 D_L01_001F0AB8[4] = {
#include "data_inc/D_L01_001F0AB8.inc"
};

u32 D_L01_001F0AC8[1] = {
#include "data_inc/D_L01_001F0AC8.inc"
};

u32 D_L01_001F0ACC[1] = {0}; /* D_L01_001F0ACC */

u32 D_L01_001F0AD0[4] = {
#include "data_inc/D_L01_001F0AD0.inc"
};

u32 D_L01_001F0AE0[4] = {
#include "data_inc/D_L01_001F0AE0.inc"
};

u32 D_L01_001F0AF0[4] = {
#include "data_inc/D_L01_001F0AF0.inc"
};

u32 D_L01_001F0B00[4] = {
#include "data_inc/D_L01_001F0B00.inc"
};

u32 D_L01_001F0B10[4] = {
#include "data_inc/D_L01_001F0B10.inc"
};

u32 D_L01_001F0B20[1] = {
#include "data_inc/D_L01_001F0B20.inc"
};

u32 D_L01_001F0B24[1] = {
#include "data_inc/D_L01_001F0B24.inc"
};

u32 D_L01_001F0B28[1] = {
#include "data_inc/D_L01_001F0B28.inc"
};

u32 D_L01_001F0B2C[1] = {
#include "data_inc/D_L01_001F0B2C.inc"
};

u32 D_L01_001F0B30[1] = {
#include "data_inc/D_L01_001F0B30.inc"
};

u32 D_L01_001F0B34[1] = {0}; /* D_L01_001F0B34 */

u32 D_L01_001F0B38[4] = {
#include "data_inc/D_L01_001F0B38.inc"
};

u32 D_L01_001F0B48[1] = {
#include "data_inc/D_L01_001F0B48.inc"
};

u32 D_L01_001F0B4C[1] = {0}; /* D_L01_001F0B4C */

u32 D_L01_001F0B50[4] = {
#include "data_inc/D_L01_001F0B50.inc"
};

u32 D_L01_001F0B60[1] = {
#include "data_inc/D_L01_001F0B60.inc"
};

u32 D_L01_001F0B64[1] = {0}; /* D_L01_001F0B64 */

u32 D_L01_001F0B68[4] = {
#include "data_inc/D_L01_001F0B68.inc"
};

u32 D_L01_001F0B78[1] = {
#include "data_inc/D_L01_001F0B78.inc"
};

u32 D_L01_001F0B7C[1] = {0}; /* D_L01_001F0B7C */

u32 D_L01_001F0B80[11] = {
#include "data_inc/D_L01_001F0B80.inc"
};

u32 D_L01_001F0BAC[1] = {
#include "data_inc/D_L01_001F0BAC.inc"
};

u32 D_L01_001F0BB0[15] = {
#include "data_inc/D_L01_001F0BB0.inc"
};

u32 D_L01_001F0BEC[1] = {
#include "data_inc/D_L01_001F0BEC.inc"
};

u32 D_L01_001F0BF0[15] = {
#include "data_inc/D_L01_001F0BF0.inc"
};

u32 D_L01_001F0C2C[1] = {
#include "data_inc/D_L01_001F0C2C.inc"
};

u32 D_L01_001F0C30[15] = {
#include "data_inc/D_L01_001F0C30.inc"
};

u32 D_L01_001F0C6C[1] = {
#include "data_inc/D_L01_001F0C6C.inc"
};

u32 D_L01_001F0C70[15] = {
#include "data_inc/D_L01_001F0C70.inc"
};

u32 D_L01_001F0CAC[1] = {
#include "data_inc/D_L01_001F0CAC.inc"
};

u32 D_L01_001F0CB0[15] = {
#include "data_inc/D_L01_001F0CB0.inc"
};

u32 D_L01_001F0CEC[1] = {
#include "data_inc/D_L01_001F0CEC.inc"
};

char D_L01_001F0CF0[16] = {
#include "data_inc/D_L01_001F0CF0.inc"
};

u32 D_L01_001F0D00[4] = {
#include "data_inc/D_L01_001F0D00.inc"
};

u32 D_L01_001F0D10[1] = {
#include "data_inc/D_L01_001F0D10.inc"
};

u32 D_L01_001F0D14[1] = {0}; /* D_L01_001F0D14 */

u32 D_L01_001F0D18[4] = {
#include "data_inc/D_L01_001F0D18.inc"
};

u32 D_L01_001F0D28[4] = {
#include "data_inc/D_L01_001F0D28.inc"
};

u32 D_L01_001F0D38[4] = {
#include "data_inc/D_L01_001F0D38.inc"
};

u32 D_L01_001F0D48[4] = {
#include "data_inc/D_L01_001F0D48.inc"
};

u32 D_L01_001F0D58[1] = {
#include "data_inc/D_L01_001F0D58.inc"
};

u32 D_L01_001F0D5C[1] = {
#include "data_inc/D_L01_001F0D5C.inc"
};

u32 D_L01_001F0D60[1] = {
#include "data_inc/D_L01_001F0D60.inc"
};

u32 D_L01_001F0D64[1] = {
#include "data_inc/D_L01_001F0D64.inc"
};

u32 D_L01_001F0D68[2] = {0}; /* D_L01_001F0D68 */

u32 D_L01_001F0D70[4] = {
#include "data_inc/D_L01_001F0D70.inc"
};

u32 D_L01_001F0D80[1] = {
#include "data_inc/D_L01_001F0D80.inc"
};

u32 D_L01_001F0D84[1] = {0}; /* D_L01_001F0D84 */

u32 D_L01_001F0D88[4] = {
#include "data_inc/D_L01_001F0D88.inc"
};

u32 D_L01_001F0D98[1] = {
#include "data_inc/D_L01_001F0D98.inc"
};

u32 D_L01_001F0D9C[1] = {0}; /* D_L01_001F0D9C */

u32 D_L01_001F0DA0[11] = {
#include "data_inc/D_L01_001F0DA0.inc"
};

u32 D_L01_001F0DCC[1] = {
#include "data_inc/D_L01_001F0DCC.inc"
};

u32 D_L01_001F0DD0[31] = {
#include "data_inc/D_L01_001F0DD0.inc"
};

u32 D_L01_001F0E4C[1] = {
#include "data_inc/D_L01_001F0E4C.inc"
};

u32 D_L01_001F0E50[15] = {
#include "data_inc/D_L01_001F0E50.inc"
};

u32 D_L01_001F0E8C[1] = {
#include "data_inc/D_L01_001F0E8C.inc"
};

u32 D_L01_001F0E90[15] = {
#include "data_inc/D_L01_001F0E90.inc"
};

u32 D_L01_001F0ECC[1] = {
#include "data_inc/D_L01_001F0ECC.inc"
};

char D_L01_001F0ED0[16] = {
#include "data_inc/D_L01_001F0ED0.inc"
};

/* Each list gives the entries and count for advancing enabled operations through their stages. */
LevelOperationList level_operation_lists[11] = {
#include "data_inc/D_L01_001F0EE0.inc"
};

u32 D_L01_001F0F38[5] = {
#include "data_inc/D_L01_001F0F38.inc"
};

/* Setup fills the first eight sound pointers for indexed lookup. */
u32 gadget_sound_table[10] = {
#include "data_inc/D_L01_001F0F50.inc"
};

u32 D_L01_001F0F78[20] = {
#include "data_inc/D_L01_001F0F78.inc"
};

u32 D_L01_001F0FC8[20] = {
#include "data_inc/D_L01_001F0FC8.inc"
};

u32 D_L01_001F1018[20] = {
#include "data_inc/D_L01_001F1018.inc"
};

u32 D_L01_001F1068[20] = {
#include "data_inc/D_L01_001F1068.inc"
};

u32 D_L01_001F10B8[18] = {
#include "data_inc/D_L01_001F10B8.inc"
};

u32 D_L01_001F1100[2] = {0}; /* D_L01_001F1100 */

u32 D_L01_001F1108[20] = {
#include "data_inc/D_L01_001F1108.inc"
};

u32 D_L01_001F1158[20] = {
#include "data_inc/D_L01_001F1158.inc"
};

u32 D_L01_001F11A8[20] = {
#include "data_inc/D_L01_001F11A8.inc"
};
