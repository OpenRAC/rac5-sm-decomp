/* Stores the result of fixing sound signatures in the global archive. */
u32 global_wad_sound_bank[1] = {0}; /* D_01EF6974 */

/* Sound updates scale this setting for the music mixer. */
f32 g_music_volume[1] = {
#include "data_inc/D_01EF69A4.inc"
};

/* Sound updates multiply this volume by the voice range. */
f32 g_vo_volume[1] = {
#include "data_inc/D_01EF69A8.inc"
};

/* Converts the voice volume setting to mixer units. */
f32 g_vo_vol_range[1] = {
#include "data_inc/D_01EF69AC.inc"
};

/* The output setter compares the requested mode with this saved mode. */
s32 g_soundOutputMode[1] = {
#include "data_inc/D_01EF69B0.inc"
};

/* Sound queries expose the positional array only while locked. */
u8 positional_array_locked[1] = {0}; /* D_01EF69B4 */

/* Level sound initialization and shutdown change this ownership state. */
s32 g_SoundCtrl[1] = {0}; /* D_01EF69BC */

/* Prevents repeated sound initialization. */
s32 sound_initialized[1] = {0}; /* D_01EF69C0 */

/* Positional pause requests store their state here. */
s32 g_SoundsPaused[1] = {0}; /* D_01EF69C4 */

/* The pending reply buffer address is cleared when both markers arrive. */
u32 gCommBusy[1] = {0}; /* D_01EF6A78 */

/* Stream setup saves its command result here. */
s32 gStreamingInited[1] = {0}; /* D_01EF6A84 */

/* Stream synchronization sets this flag when the read completes. */
s32 gSSReadDone[1] = {0}; /* D_01EF6A90 */

/* The fill index selects a command buffer whose first word counts commands. */
IntegerAddress gSndCommandBuffePtr[2] = {
#include "data_inc/D_01EF6A98.inc"
};

/* Buffer and command indices select a reply callback and its argument. */
SoundCallbackPointer gSndCommandReturnDefPtr[2] = {
#include "data_inc/D_01EF6AA8.inc"
};

/* The batch index selects reply words for command callbacks. */
IntegerAddress gReturnValuesPtr[2] = {
#include "data_inc/D_01EF6AB0.inc"
};

/* Holds queued sound commands until caching ends. */
s32 gCaching[1] = {0}; /* D_01EF6ABC */

/* Sound flushing calls this function with the abort reply and then clears it. */
u32 snd_abort_callback[1] = {0}; /* D_01EF6ADC */

/* The leading signed argument accompanies the abort reply in the callback. */
s32 snd_abort_argument[4] = {0}; /* D_01EF6AE0 */

/* Suppresses sound command diagnostics. */
s32 gPrefs_Silent[1] = {0}; /* D_01EF6AF0 */

/* Remembers whether the last completed reply used the synchronous buffer. */
s32 snd_reply_status[1] = {
#include "data_inc/D_01EF6AF4.inc"
};

/* Each channel skips repeated buffer clearing while silent. */
s32 rad_channel_silent[2] = {0}; /* D_01EFC1B8 */

/* Callback address read by the remote sound command routine. */
u32 sd_remote_callback[1] = {0}; /* D_01EFE3D8 */

/* Starts with the global pointer restored for remote sound callbacks. */
u32 sd_remote_callback_context[5] = {
#include "data_inc/D_01EFE3DC.inc"
};

/* Current handler for the first transfer interrupt, returned when replaced. */
s32 _sce_sdr_transIntr0Hdr[1] = {0}; /* D_01EFE3F0 */

/* Current handler for the second transfer interrupt, returned when replaced. */
s32 _sce_sdr_transIntr1Hdr[1] = {0}; /* D_01EFE3F4 */

/* Handler for the sound processor interrupt. */
s32 _sce_sdr_spu2IntrHdr[1] = {0}; /* D_01EFE3F8 */

/* Argument saved for the first transfer interrupt handler. */
s32 _sce_sdr_transIntr0Arg[1] = {0}; /* D_01EFE3FC */

/* Argument saved for the second transfer interrupt handler. */
s32 _sce_sdr_transIntr1Arg[1] = {0}; /* D_01EFE400 */

/* Argument saved for the sound processor interrupt handler. */
s32 _sce_sdr_spu2IntrArg[1] = {0}; /* D_01EFE404 */

/* Global pointer saved for the first transfer interrupt handler. */
u32 _sce_sdr_transIntr0Gp[1] = {0}; /* D_01EFE408 */

/* Global pointer saved for the second transfer interrupt handler. */
u32 _sce_sdr_transIntr1Gp[1] = {0}; /* D_01EFE40C */

/* Starts with the global pointer for the sound processor interrupt handler. */
u32 _sce_sdr_spu2IntrGp[6] = {
#include "data_inc/D_01EFE410.inc"
};

/* Suffix appended for the left audio channel. */
char atrac_left_suffix[7] = {
#include "data_inc/D_01F1FFD0.inc"
};

u8 D_01F1FFD7[1] = {0}; /* D_01F1FFD7 */

/* Suffix appended for the right audio channel. */
char atrac_right_suffix[7] = {
#include "data_inc/D_01F1FFD8.inc"
};

/* Reports the file and line when binding a sound service fails. */
char snd_bind_error_format[40] = {
#include "data_inc/D_01F20228.inc"
};

/* File name printed on sound service binding failure. */
char snd_bind_source[30] = {
#include "data_inc/D_01F20250.inc"
};

u16 D_01F2026E[1] = {0}; /* D_01F2026E */

/* Printed when the sound reply markers are incomplete. */
char snd_reply_marker_message[82] = {
#include "data_inc/D_01F20270.inc"
};

char D_01F202C2[54] = {
#include "data_inc/D_01F202C2.inc"
};

/* Printed while waiting for the sound service to become available. */
char snd_rpc_busy_message[26] = {
#include "data_inc/D_01F202F8.inc"
};

char D_01F20312[358] = {
#include "data_inc/D_01F20312.inc"
};

/* Reports a pending disc request during a main processor bank load. */
char snd_ee_bank_busy_message[50] = {
#include "data_inc/D_01F20478.inc"
};

char D_01F204AA[118] = {
#include "data_inc/D_01F204AA.inc"
};

/* Reports a pending disc request during a remote bank load. */
char snd_iop_bank_busy_message[51] = {
#include "data_inc/D_01F20520.inc"
};

char D_01F20553[381] = {
#include "data_inc/D_01F20553.inc"
};

/* Reports an oversized synchronous sound command. */
char snd_sync_size_error[67] = {
#include "data_inc/D_01F206D0.inc"
};

u8 D_01F20713[5] = {0}; /* D_01F20713 */

/* Reports an oversized asynchronous sound command. */
char snd_async_size_error[34] = {
#include "data_inc/D_01F20718.inc"
};

u16 D_01F2073A[3] = {0}; /* D_01F2073A */

/* Reports the current sound buffer and its first word during a retry. */
char snd_command_buffer_format[96] = {
#include "data_inc/D_01F20740.inc"
};

/* Reports the number of sound command retries. */
char snd_command_attempts_format[44] = {
#include "data_inc/D_01F207A0.inc"
};
