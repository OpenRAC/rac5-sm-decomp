/* Count adjusted when opening and releasing file handles. */
u32 g_nOpenFileHandles[1] = {0}; /* D_01EDC80C */

u32 D_01EDC810[1] = {0}; /* D_01EDC810 */

/* Cleared during file system initialization and shutdown. */
s32 g_higIoOpenFilesMutex[1] = {0}; /* D_01EDC814 */

/* First word cleared during asynchronous file setup and shutdown. */
s32 g_higIoOpenAsyncFilesMutex[4] = {
#include "data_inc/D_01EDC818.inc"
};

/* First word gives the loading image size. */
u8 cdloading_gim_size[13] = {
#include "data_inc/D_01EDD004.inc"
};

/* First byte keeps the main loop running until shutdown. */
u8 g_MainThreadOn[15] = {
#include "data_inc/D_01EDD011.inc"
};

/* Boot passes the loading image and its size to the texture loader. */
u8 cdloading_gim[2448] = {
#include "data_inc/D_01EDD020.inc"
};

/* Number of static directional lights supplied to lighting setup. */
u32 g_nStaticDirectionalLights[1] = {0}; /* D_01EDD9B0 */

/* Selects the local module name table when set. */
u32 g_UseLocalRelFiles[1] = {0}; /* D_01EDD9C0 */

/* Thread identifier recorded when starting a level load. */
s32 g_GameLoadThread[1] = {0}; /* D_01EDDAE8 */

u32 g_fly_trans_1[1416] = {
#include "data_inc/D_01EDE360.inc"
};

u32 g_fly_trans_2[1416] = {
#include "data_inc/D_01EDF980.inc"
};

u32 g_fly_trans_3[1416] = {
#include "data_inc/D_01EE0FA0.inc"
};

u32 g_fly_trans_4[1416] = {
#include "data_inc/D_01EE25C0.inc"
};

u32 g_land_trans_1[1416] = {
#include "data_inc/D_01EE3C00.inc"
};

u32 g_land_trans_2[1416] = {
#include "data_inc/D_01EE5220.inc"
};

u32 g_land_trans_3[1416] = {
#include "data_inc/D_01EE6840.inc"
};

u32 g_clank_trans_1[1416] = {
#include "data_inc/D_01EE7E70.inc"
};

u32 g_clank_trans_2[1416] = {
#include "data_inc/D_01EE9490.inc"
};

u32 g_clank_trans_3[1416] = {
#include "data_inc/D_01EEAAB0.inc"
};

u32 g_clank_land_trans_1[1416] = {
#include "data_inc/D_01EEC0E0.inc"
};

u32 g_clank_land_trans_2[1416] = {
#include "data_inc/D_01EED700.inc"
};

u32 g_clank_land_trans_3[1416] = {
#include "data_inc/D_01EEED20.inc"
};

/* The frontend clears the leading particle update flag. */
u8 g_par_hackUpdateOnlyRun[16] = {
#include "data_inc/D_01EF0D8C.inc"
};

/* The vertical sync interrupt increments this counter. */
s32 g_PS2_VSYNC_COUNT[1] = {0}; /* D_01EF57B4 */

u32 D_01EF57B8[1] = {0}; /* D_01EF57B8 */

/* Frame completion passes this counter to the swap routine then increments it. */
s32 system_swap_frame_number[1] = {0}; /* D_01EF57BC */

/* The decompression callback waits on asynchronous reads from this file handle. */
s32 wad_decomp_file[1] = {0}; /* D_01EF5CE4 */

/* Page coordinates select a block for full word texture reads. */
s32 block32[32] = {
#include "data_inc/D_01EF5D20.inc"
};

/* Local coordinates select a word within the texture column. */
s32 columnWord32[16] = {
#include "data_inc/D_01EF5DA0.inc"
};

/* Page coordinates select a block for halfword texture reads. */
s32 block16[32] = {
#include "data_inc/D_01EF5DE0.inc"
};

/* Local coordinates select a word containing the requested halfword. */
s32 columnWord16[32] = {
#include "data_inc/D_01EF5E60.inc"
};

/* Local coordinates select the halfword within that word. */
s32 columnHalf16[32] = {
#include "data_inc/D_01EF5EE0.inc"
};

/* Page coordinates select a block for byte texture writes. */
s32 block8[32] = {
#include "data_inc/D_01EF5F60.inc"
};

/* Column parity selects a row of word offsets for byte writes. */
s32 columnWord8[128] = {
#include "data_inc/D_01EF5FE0.inc"
};

/* Local coordinates select the byte within a word. */
s32 columnByte8[64] = {
#include "data_inc/D_01EF61E0.inc"
};

/* Page coordinates select a block for packed nibble writes. */
s32 block4[32] = {
#include "data_inc/D_01EF62E0.inc"
};

/* Column parity selects a row of word offsets for nibble writes. */
s32 columnWord4[256] = {
#include "data_inc/D_01EF6360.inc"
};

/* The low bit selects the nibble and the remaining bits select the byte. */
s32 columnByte4[129] = {
#include "data_inc/D_01EF6760.inc"
};

/* Module loading checks this flag before initializing the module system. */
u8 higModuleSystemInitialized[1] = {0}; /* D_01EF6964 */

u8 D_01EF6965[3] = {0}; /* D_01EF6965 */

/* Heap initialization uses the leading address for a heap block. */
u32 _higPs2Heap[3] = {
#include "data_inc/D_01EF6968.inc"
};

/* Music playback adds track offsets to this starting sector. */
u32 g_VAGWADLOC[1] = {
#include "data_inc/D_01EF69A0.inc"
};

/* The expected reply count locates the final completion marker. */
s32 gAwaitingInts[1] = {0}; /* D_01EF6A7C */

/* The sound flush routine calls this function on read completion. */
u32 gCdCallback[1] = {0}; /* D_01EF6A88 */

/* The flush routine checks this read request before dispatching its callback. */
s32 gSSRead[1] = {0}; /* D_01EF6A8C */

/* The flush routine clears this flag after handling the abort reply. */
s32 gLoadingFromFS[1] = {0}; /* D_01EF6A94 */

/* Queuing a sound packet reduces the available bytes in the selected buffer. */
s32 gCommandBuffeBytesAvail[2] = {
#include "data_inc/D_01EF6AA0.inc"
};

u32 boot_frame_records_0[18] = {
#include "data_inc/D_01EF6AFC.inc"
};

u32 boot_frame_records_1[18] = {
#include "data_inc/D_01EF6B44.inc"
};

u32 boot_frame_records_2[380] = {
#include "data_inc/D_01EF6B94.inc"
};

u32 boot_frame_records_3[228] = {
#include "data_inc/D_01EF7188.inc"
};

u32 boot_frame_records_4[40] = {
#include "data_inc/D_01EF751C.inc"
};

u32 boot_frame_records_5[21] = {
#include "data_inc/D_01EF75BC.inc"
};

u32 boot_frame_records_6[226] = {
#include "data_inc/D_01EF7610.inc"
};

u32 boot_frame_records_7[286] = {
#include "data_inc/D_01EF7A20.inc"
};

/* Allocation adds this accumulated size to the final request. */
u32 rad_pending_bytes[1] = {0}; /* D_01EFB020 */

/* Counts queued allocation results until the combined allocation. */
u32 rad_pending_count[1] = {0}; /* D_01EFB024 */

/* Each queued pointer receives its slice of the combined allocation. */
RadResultList rad_result_slots[1] = {
#include "data_inc/D_01EFB028.inc"
};

/* Each queued size advances the pointer to the next slice. */
RadSizeList rad_request_sizes[1] = {
#include "data_inc/D_01EFB02C.inc"
};

/* Reaching this count doubles the size of the request arrays. */
u32 rad_request_capacity[1] = {
#include "data_inc/D_01EFB030.inc"
};

/* The memory setter supplies this optional allocation function. */
u32 rad_allocator[1] = {0}; /* D_01EFB034 */

/* The allocator copies this word into the header before the returned pointer. */
u32 rad_allocation_header[1] = {0}; /* D_01EFB038 */

/* Startup increments this count and file operations require a nonzero count. */
s32 rad_iop_start_count[1] = {0}; /* D_01EFC160 */

/* Suppresses asynchronous completion and sound callbacks. */
s32 rad_iop_callbacks_disabled[1] = {0}; /* D_01EFC164 */

/* The leading counter selects the interrupt variant of command dispatch. */
s32 rad_iop_handler_depth[2] = {
#include "data_inc/D_01EFC168.inc"
};

/* Cache lookup and file close compare the file identifier for each page slot. */
u32 rad_cache_files[16] = {
#include "data_inc/D_01EFC170.inc"
};

/* New cache entries receive this increasing sequence number. */
u32 rad_cache_sequence[1] = {0}; /* D_01EFC1B0 */

/* The channel selects the sound callback output and transfer source. */
ByteAddress rad_channel_buffers[2] = {0}; /* D_01EFC1C0 */

u32 D_01EFC768[6] = {0}; /* D_01EFC768 */

u32 D_01EFD8C4[3] = {0}; /* D_01EFD8C4 */

u32 D_01EFD910[268] = {0}; /* D_01EFD910 */

/* Parity lookup indexed by each input byte. */
u8 ecc_byte_parity[256] = {
#include "data_inc/D_01EFE2D8.inc"
};

u16 D_01EFE428[3] = {
#include "data_inc/D_01EFE428.inc"
};

/* First byte supplies the summer time setting on development hardware. */
u8 scf_summer_time_default[2] = {0}; /* D_01EFE42E */

/* Starts with the cached system identifier checked for development hardware. */
SystemIdentifierStorage scf_identifier[1] = {
#include "data_inc/D_01EFE430.inc"
};

/* Digit characters indexed by the remainder after division by the radix. */
char itoa_digits[37] = {
#include "data_inc/D_01EFEA98.inc"
};

u32 __ps2_klibinfo__[3] = {
#include "data_inc/D_01EFEF30.inc"
};

/* Identifier returned after starting the library helper thread. */
s32 kernel_helper_thread[1] = {0}; /* D_01EFEF48 */

/* Prevents repeated remote call initialization. */
s32 sif_rpc_initialized[1] = {0}; /* D_01EFEF54 */

/* Checked before allocating memory from the remote heap. */
s32 iop_heap_bind_state[1] = {
#include "data_inc/D_01EFEFF4.inc"
};

/* Checked before connecting to the module service. */
s32 module_service_bind_state[1] = {
#include "data_inc/D_01EFEFF8.inc"
};

/* Alternate signature pointer for module service version checks. */
u32 module_alternate_signature[1] = {
#include "data_inc/D_01EFEFFC.inc"
};

/* Address derived from the positions of two system call handlers. */
u32 kernel_syscall_table[1] = {0}; /* D_01EFF000 */

u32 D_01EFF004[1] = {0}; /* D_01EFF004 */

/* System calls installed while locating the kernel call table. */
KernelCallEntry kernel_probe_calls[2] = {
#include "data_inc/D_01EFF008.inc"
};

/* Semaphore held by the outermost allocator lock. */
s32 __sce_sema_id[1] = {0}; /* D_01EFF018 */

/* Secondary semaphore created during runtime startup. */
s32 __sce_eh_sema_id[1] = {0}; /* D_01EFF01C */

/* Bytes copied to kernel memory by program execution setup. */
u8 exec_kernel_image[1960] = {
#include "data_inc/D_01EFF020.inc"
};

/* System call slots and handlers used during program execution setup. */
KernelCallEntry SysExecPS2Entry[3] = {
#include "data_inc/D_01EFF7C8.inc"
};

/* System call installed while copying program arguments. */
KernelCallEntry exec_argument_call[1] = {
#include "data_inc/D_01EFF7E0.inc"
};

/* First block copied by alarm initialization. */
u8 alarm_kernel_image[1856] = {
#include "data_inc/D_01EFF7E8.inc"
};

/* Second block copied by alarm initialization. */
u8 alarm_aux_image[40] = {
#include "data_inc/D_01EFFF28.inc"
};

/* System call slots and handlers used by alarm setup. */
KernelCallEntry alarm_kernel_calls[8] = {
#include "data_inc/D_01EFFF50.inc"
};

/* Timer initialization sets the counters and queue head. The final bytes are unidentified. */
TimerState timer_state[1] = {
#include "data_inc/D_01EFFF90.inc"
};

/* Pointer to the table walked on reboot notification. */
u32 sif_reboot_notify_table[1] = {0}; /* D_01EFFFB8 */

/* Number of entries read by the reboot notification handler. */
s32 sif_reboot_notify_count[1] = {0}; /* D_01EFFFBC */

/* Startup copies the translation buffer extension as a single range. */
u8 tlb_extension[816] = {
#include "data_inc/D_01EFFFC0.inc"
};

u32 _kTLBRefillHandler[2] = {0}; /* D_01F002F0 */

u32 _kDebugHandler[16] = {0}; /* D_01F002F8 */

/* Pointer to the staging area for the program path and arguments. */
u32 _kExecArg[1] = {0}; /* D_01F00338 */

u32 D_01F0033C[1] = {0}; /* D_01F0033C */

/* Starts with the system call entries used by translation buffer setup. */
TlbCallStorage tlb_call[1] = {
#include "data_inc/D_01F00340.inc"
};

u32 TLBInfo[7] = {
#include "data_inc/D_01F005F0.inc"
};

/* Command line token tested before setting the IM flag. */
char cmd_im_option[3] = {
#include "data_inc/D_01F1C118.inc"
};

BootDispatchParseCommandLine parse_command_line_switch_targets[1] = {
#include "data_inc/D_01F1C130.inc"
};

/* Host prefix skipped during filename expansion. */
char umd_host_prefix[5] = {
#include "data_inc/D_01F1C2B0.inc"
};

u8 D_01F1C2B5[3] = {0}; /* D_01F1C2B5 */

/* Disc prefix skipped during filename expansion. */
char umd_disc_prefix[6] = {
#include "data_inc/D_01F1C2B8.inc"
};

u16 D_01F1C2BE[1] = {0}; /* D_01F1C2BE */

/* Disc device prefix for paths copied directly. */
char umd_disc_device[8] = {
#include "data_inc/D_01F1C2C0.inc"
};

/* Host device prefix tested before rewriting a project path. */
char umd_host_device[7] = {
#include "data_inc/D_01F1C2C8.inc"
};

u8 D_01F1C2CF[1] = {0}; /* D_01F1C2CF */

/* Project directory prefix replaced during host path expansion. */
char umd_host_project_prefix[32] = {
#include "data_inc/D_01F1C2D0.inc"
};

u32 g_identityMatrix43[12] = {
#include "data_inc/D_01F1E6A8.inc"
};

/* Starts with the vector copied into the first sound record. */
VectorSlot g_zeroVec3[1] = {0}; /* D_01F1E6D8 */

/* File mode prefix tested for read access with updates. */
char hit_mode_read_update[3] = {
#include "data_inc/D_01F1F548.inc"
};

u8 D_01F1F54B[5] = {0}; /* D_01F1F54B */

/* File mode prefix tested for write access with updates. */
char hit_mode_write_update[3] = {
#include "data_inc/D_01F1F550.inc"
};

u8 D_01F1F553[5] = {0}; /* D_01F1F553 */

/* File mode prefix tested for append access with updates. */
char hit_mode_append_update[3] = {
#include "data_inc/D_01F1F558.inc"
};

u8 D_01F1F55B[5] = {0}; /* D_01F1F55B */

/* File mode prefix tested for read access. */
char hit_mode_read[2] = {
#include "data_inc/D_01F1F560.inc"
};

u16 D_01F1F562[3] = {0}; /* D_01F1F562 */

/* File mode prefix tested for write access. */
char hit_mode_write[2] = {
#include "data_inc/D_01F1F568.inc"
};

u16 D_01F1F56A[3] = {0}; /* D_01F1F56A */

/* File mode prefix tested for append access. */
char hit_mode_append[2] = {
#include "data_inc/D_01F1F570.inc"
};

u16 D_01F1F572[3] = {0}; /* D_01F1F572 */

/* Starts with file seek origins indexed by the requested mode. */
SeekModeBlock hit_seek_modes[1] = {
#include "data_inc/D_01F1F578.inc"
};

char D_01F1F628[3] = {
#include "data_inc/D_01F1F628.inc"
};

char D_01F1F62B[37] = {
#include "data_inc/D_01F1F62B.inc"
};

/* File access mode for loading a module. */
char module_open_mode[3] = {
#include "data_inc/D_01F1FD78.inc"
};

u8 D_01F1FD7B[5] = {0}; /* D_01F1FD7B */

/* File name reported for module removal assertions. */
char module_remove_source[21] = {
#include "data_inc/D_01F1FD80.inc"
};

u8 D_01F1FD95[3] = {0}; /* D_01F1FD95 */

/* Assertion text for a negative module identifier. */
char module_negative_id_assert[11] = {
#include "data_inc/D_01F1FD98.inc"
};

u8 D_01F1FDA3[5] = {0}; /* D_01F1FDA3 */

/* Assertion text for a module identifier past the last slot. */
char module_upper_bound_assert[31] = {
#include "data_inc/D_01F1FDA8.inc"
};

u32 nothrow[2] = {0}; /* D_01F20920 */

BootDispatchModuleRelocation module_relocation_switch_targets[1] = {
#include "data_inc/D_01F20C20.inc"
};

/* Double added to the input before returning a rounded result. */
u32 floor_inexact_operand[2] = {
#include "data_inc/D_01F20D70.inc"
};

char D_01F20D78[5] = {
#include "data_inc/D_01F20D78.inc"
};

u8 D_01F20D7D[11] = {
#include "data_inc/D_01F20D7D.inc"
};

char D_01F20D88[6] = {
#include "data_inc/D_01F20D88.inc"
};

u16 D_01F20D8E[1] = {0}; /* D_01F20D8E */

char D_01F20D90[6] = {
#include "data_inc/D_01F20D90.inc"
};

u16 D_01F20D96[1] = {0}; /* D_01F20D96 */

char D_01F20D98[7] = {
#include "data_inc/D_01F20D98.inc"
};

u8 D_01F20D9F[1] = {0}; /* D_01F20D9F */

u32 D_01F20DA0[6] = {
#include "data_inc/D_01F20DA0.inc"
};

char D_01F20DB8[6] = {
#include "data_inc/D_01F20DB8.inc"
};

u16 D_01F20DBE[5] = {
#include "data_inc/D_01F20DBE.inc"
};

char D_01F20DC8[5] = {
#include "data_inc/D_01F20DC8.inc"
};

u8 D_01F20DCD[11] = {
#include "data_inc/D_01F20DCD.inc"
};

char D_01F20DD8[5] = {
#include "data_inc/D_01F20DD8.inc"
};

u8 D_01F20DDD[27] = {
#include "data_inc/D_01F20DDD.inc"
};

char D_01F20DF8[6] = {
#include "data_inc/D_01F20DF8.inc"
};

u16 D_01F20DFE[5] = {
#include "data_inc/D_01F20DFE.inc"
};

u32 D_01F20E08[154] = {
#include "data_inc/D_01F20E08.inc"
};

/* Starts with rounding offsets selected by the sign of the exponent argument. */
u32 exp_rounding_offsets[6] = {
#include "data_inc/D_01F21080.inc"
};

/* High parts of the natural logarithm of two indexed by sign. */
f32 exp_log_high[2] = {
#include "data_inc/D_01F21098.inc"
};

/* Starts with low parts of the natural logarithm of two indexed by sign. */
f32 exp_log_low[8] = {
#include "data_inc/D_01F210A0.inc"
};

/* Starts with the result returned above the exponential overflow threshold. */
u32 exp_overflow_result[4] = {
#include "data_inc/D_01F210C0.inc"
};

/* Zero result indexed by the sign of the dividend. */
f32 fmod_signed_zero[2] = {
#include "data_inc/D_01F210D0.inc"
};

u32 D_01F210D8[12] = {
#include "data_inc/D_01F210D8.inc"
};

u32 D_01F21108[34] = {
#include "data_inc/D_01F21108.inc"
};

u32 D_01F21190[240] = {
#include "data_inc/D_01F21190.inc"
};

u32 D_01F21550[26] = {
#include "data_inc/D_01F21550.inc"
};

u32 D_01F215B8[28] = {
#include "data_inc/D_01F215B8.inc"
};

u32 D_01F21628[28] = {
#include "data_inc/D_01F21628.inc"
};

u32 D_01F21698[24] = {
#include "data_inc/D_01F21698.inc"
};

/* Polynomial coefficients used by the tangent kernel. */
f32 tangent_coefficients[14] = {
#include "data_inc/D_01F216F8.inc"
};

u32 D_01F2173C[1] = {0}; /* D_01F2173C */

/* Double precision offsets added and removed according to the input sign. */
u32 rint_rounding_offsets[4] = {
#include "data_inc/D_01F21740.inc"
};

u32 D_01F21750[12] = {
#include "data_inc/D_01F21750.inc"
};

u32 D_01F21780[22] = {
#include "data_inc/D_01F21780.inc"
};

char D_01F217D8[33] = {
#include "data_inc/D_01F217D8.inc"
};

char D_01F217F9[47] = {
#include "data_inc/D_01F217F9.inc"
};

char D_01F21828[28] = {
#include "data_inc/D_01F21828.inc"
};

u32 D_01F21844[1] = {0}; /* D_01F21844 */

char D_01F21848[48] = {
#include "data_inc/D_01F21848.inc"
};

char D_01F21878[144] = {
#include "data_inc/D_01F21878.inc"
};

char D_01F21908[20] = {
#include "data_inc/D_01F21908.inc"
};

u32 pmemb16[2] = {
#include "data_inc/D_01F21E60.inc"
};

u32 pmemwYscale[2] = {
#include "data_inc/D_01F21E68.inc"
};

u32 pmemw7F00[2] = {
#include "data_inc/D_01F21E70.inc"
};

u32 pmemwYScale[2] = {
#include "data_inc/D_01F21E78.inc"
};

u32 pmemw0080[16] = {
#include "data_inc/D_01F21E80.inc"
};

/* Source of the transfer to the remote processor during startup. */
u8 IOPSideData[7296] = {
#include "data_inc/D_01F21EC0.inc"
};

/* Parent directory entry skipped during recursive removal. */
char device_parent_entry[3] = {
#include "data_inc/D_01F25FC8.inc"
};

u8 D_01F25FCB[5] = {0}; /* D_01F25FCB */

/* Current directory entry skipped during recursive removal. */
char device_current_entry[2] = {
#include "data_inc/D_01F25FD0.inc"
};

u16 D_01F25FD2[7] = {0}; /* D_01F25FD2 */

u8 D_01F260A5[3] = {0}; /* D_01F260A5 */

u8 D_01F260AF[1] = {0}; /* D_01F260AF */

u8 D_01F260C3[5] = {0}; /* D_01F260C3 */

u8 D_01F260CB[5] = {0}; /* D_01F260CB */

u16 D_01F260D6[1] = {0}; /* D_01F260D6 */

u8 D_01F260ED[3] = {0}; /* D_01F260ED */

u16 D_01F260F2[3] = {0}; /* D_01F260F2 */

u8 D_01F26101[7] = {0}; /* D_01F26101 */

u8 D_01F2610D[3] = {0}; /* D_01F2610D */

u8 D_01F26119[7] = {0}; /* D_01F26119 */

u32 D_01F26124[1] = {0}; /* D_01F26124 */

u32 D_01F26134[1] = {0}; /* D_01F26134 */

char D_01F26140[31] = {
#include "data_inc/D_01F26140.inc"
};

u8 D_01F2615F[1] = {0}; /* D_01F2615F */

u16 D_01F26162[3] = {0}; /* D_01F26162 */

char D_01F26168[16] = {
#include "data_inc/D_01F26168.inc"
};

char D_01F26178[3] = {
#include "data_inc/D_01F26178.inc"
};

char D_01F2617B[21] = {
#include "data_inc/D_01F2617B.inc"
};

u8 D_01F26193[5] = {0}; /* D_01F26193 */

u8 D_01F262A7[1] = {0}; /* D_01F262A7 */

u16 D_01F262AE[1] = {0}; /* D_01F262AE */

u8 D_01F262B5[3] = {0}; /* D_01F262B5 */

u8 D_01F262BD[3] = {0}; /* D_01F262BD */

u8 D_01F262C5[3] = {0}; /* D_01F262C5 */

u8 D_01F262CB[5] = {0}; /* D_01F262CB */

u8 D_01F262D3[5] = {0}; /* D_01F262D3 */

u8 D_01F262DB[5] = {0}; /* D_01F262DB */

u8 D_01F262E3[5] = {0}; /* D_01F262E3 */

u32 D_01F262EC[1] = {0}; /* D_01F262EC */

u32 D_01F262F4[1] = {0}; /* D_01F262F4 */

u8 D_01F262FD[3] = {0}; /* D_01F262FD */

u8 D_01F26303[5] = {0}; /* D_01F26303 */

u32 D_01F26308[2] = {0}; /* D_01F26308 */

u16 D_01F26312[3] = {0}; /* D_01F26312 */

char D_01F2631B[69] = {
#include "data_inc/D_01F2631B.inc"
};

u16 D_01F2636E[1] = {0}; /* D_01F2636E */

u16 D_01F2637E[1] = {0}; /* D_01F2637E */

u16 D_01F2638E[1] = {0}; /* D_01F2638E */

/* Double added to the input before rounding down. */
u32 sn_floor_inexact_operand[2] = {
#include "data_inc/D_01F272C0.inc"
};

u32 D_01F272C8[28] = {
#include "data_inc/D_01F272C8.inc"
};

/* Starts with the double returned for zero input to the natural logarithm. */
u32 sn_log_zero_result[8] = {
#include "data_inc/D_01F27338.inc"
};

/* Double returned for zero input to the common logarithm. */
u32 sn_decimal_log_zero_result[2] = {
#include "data_inc/D_01F27358.inc"
};

/* Factors used for the low bits of the power of five. */
s32 mprec_small_powers_of_five[4] = {
#include "data_inc/D_01F273B0.inc"
};

/* Name shared by the helper semaphore and thread. */
char kernel_helper_name[19] = {
#include "data_inc/D_01F27500.inc"
};

char D_01F27513[29] = {
#include "data_inc/D_01F27513.inc"
};

char D_01F27530[37] = {
#include "data_inc/D_01F27530.inc"
};

char D_01F27555[75] = {
#include "data_inc/D_01F27555.inc"
};

char D_01F275A0[5] = {
#include "data_inc/D_01F275A0.inc"
};

u8 D_01F275A5[43] = {
#include "data_inc/D_01F275A5.inc"
};

char D_01F275D0[17] = {
#include "data_inc/D_01F275D0.inc"
};

u8 D_01F275E1[415] = {
#include "data_inc/D_01F275E1.inc"
};

/* Starts with the command packet appended to a transfer list. */
SifInterruptPacketStorage sif_interrupt_packet[1] = {
#include "data_inc/D_01F27780.inc"
};

/* Semaphore name used when binding a remote service. */
char sif_bind_sema_name[14] = {
#include "data_inc/D_01F277A0.inc"
};

u16 D_01F277AE[1] = {0}; /* D_01F277AE */

/* Semaphore name used when calling a remote service. */
char sif_call_sema_name[14] = {
#include "data_inc/D_01F277B0.inc"
};

u16 D_01F277BE[1] = {0}; /* D_01F277BE */

char D_01F27848[16] = {
#include "data_inc/D_01F27848.inc"
};

char D_01F27858[8] = {
#include "data_inc/D_01F27858.inc"
};

u8 D_01F27871[7] = {0}; /* D_01F27871 */

u16 D_01F2788A[3] = {0}; /* D_01F2788A */

u16 D_01F278A2[3] = {0}; /* D_01F278A2 */

u8 D_01F278B9[7] = {0}; /* D_01F278B9 */

char D_01F278D2[30] = {
#include "data_inc/D_01F278D2.inc"
};

u8 D_01F27903[5] = {0}; /* D_01F27903 */

char D_01F27908[18] = {
#include "data_inc/D_01F27908.inc"
};

u16 D_01F2791A[3] = {0}; /* D_01F2791A */

u8 D_01F2797B[5] = {0}; /* D_01F2797B */

u16 D_01F27992[3] = {0}; /* D_01F27992 */

u32 D_01F279AC[1] = {0}; /* D_01F279AC */

u8 D_01F279C3[5] = {0}; /* D_01F279C3 */

u8 D_01F279DB[5] = {0}; /* D_01F279DB */

u8 D_01F279F1[7] = {0}; /* D_01F279F1 */

u16 D_01F27A0A[3] = {0}; /* D_01F27A0A */

u32 D_01F27A24[1] = {0}; /* D_01F27A24 */

char D_01F27A3B[69] = {
#include "data_inc/D_01F27A3B.inc"
};

/* Prefix used to construct the reboot argument. */
char sif_reboot_prefix[11] = {
#include "data_inc/D_01F27A80.inc"
};

u8 byte_bit_length_0[256] = {
#include "data_inc/D_01F27B58.inc"
};

u8 byte_bit_length_1[256] = {
#include "data_inc/D_01F27C58.inc"
};

u8 byte_bit_length_2[256] = {
#include "data_inc/D_01F27D58.inc"
};

u8 byte_bit_length_3[256] = {
#include "data_inc/D_01F27E58.inc"
};

u8 D_PAL_01F275E1[415] = {
#include "data_inc/D_PAL_01F275E1.inc"
};
