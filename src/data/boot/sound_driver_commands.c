/* The pending reply buffer address is cleared when both markers arrive. */
u32 gCommBusy[1] = {0}; /* D_01EF6A78 */

/* The fill index selects a command buffer whose first word counts commands. */
SoundBatchPointer gSndCommandBuffePtr[2] = {
#include "data_inc/D_01EF6A98.inc"
};

/* Queuing a sound packet reduces the available bytes in the selected buffer. */
s32 gCommandBuffeBytesAvail[2] = {
#include "data_inc/D_01EF6AA0.inc"
};

/* Buffer and command indices select a reply callback and its argument. */
SoundCallbackPointer gSndCommandReturnDefPtr[2] = {
#include "data_inc/D_01EF6AA8.inc"
};

/* The batch index selects reply words for command callbacks. */
SoundBatchPointer gReturnValuesPtr[2] = {
#include "data_inc/D_01EF6AB0.inc"
};

/* Selects the sound command buffer being filled. */
s32 gCommandFillBuffer[1] = {0}; /* D_01EF6AB8 */

/* Holds queued sound commands until caching ends. */
s32 gCaching[1] = {0}; /* D_01EF6ABC */

/* Prevents overlapping bank loads while a reply is pending. */
s32 gLoadBusy[1] = {0}; /* D_01EF6AC0 */

/* The leading callback and argument are saved during bank loading and cleared on reply. */
SoundLoadData gLoadReturnDef[1] = {0}; /* D_01EF6AC8 */

/* Suppresses sound command diagnostics. */
s32 gPrefs_Silent[1] = {0}; /* D_01EF6AF0 */

/* Reports the file and line when binding a sound service fails. */
char snd_bind_error_format[40] = {
#include "data_inc/D_01F20228.inc"
};

/* File name printed on sound service binding failure. */
char snd_bind_source[30] = {
#include "data_inc/D_01F20250.inc"
};

/* Printed while waiting for the sound service to become available. */
char snd_rpc_busy_message[26] = {
#include "data_inc/D_01F202F8.inc"
};

/* Reports an oversized asynchronous sound command. */
char snd_async_size_error[34] = {
#include "data_inc/D_01F20718.inc"
};

/* Reports the current sound buffer and its first word during a retry. */
char snd_command_buffer_format[96] = {
#include "data_inc/D_01F20740.inc"
};

/* Reports the number of sound command retries. */
char snd_command_attempts_format[44] = {
#include "data_inc/D_01F207A0.inc"
};
