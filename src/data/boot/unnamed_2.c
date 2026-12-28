u8 D_01F1EFA3[5] = {0}; /* D_01F1EFA3 */

u16 D_01F1EFB6[1] = {0}; /* D_01F1EFB6 */

u8 D_01F1EFBF[1] = {0}; /* D_01F1EFBF */

u8 D_01F1EFC7[1] = {0}; /* D_01F1EFC7 */

u16 D_01F1EFCE[1] = {0}; /* D_01F1EFCE */

u8 D_01F1EFD7[1] = {0}; /* D_01F1EFD7 */

u8 D_01F1EFEF[313] = {
#include "data_inc/D_01F1EFEF.inc"
};

/* Source name used for animation allocations. */
char animation_allocation_source[21] = {
#include "data_inc/D_01F1F370.inc"
};

u8 D_01F1F385[451] = {
#include "data_inc/D_01F1F385.inc"
};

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

u8 D_01F1F62B[37] = {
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

/* Main archive loaded into the global state. */
char global_wad_path[19] = {
#include "data_inc/D_01F1FE50.inc"
};

u8 D_01F1FE63[5] = {0}; /* D_01F1FE63 */

/* Additional archive loaded alongside the global archive. */
char global_wad_secondary_path[19] = {
#include "data_inc/D_01F1FE68.inc"
};

u8 D_01F1FE7B[5] = {0}; /* D_01F1FE7B */

/* Source name passed to aligned archive allocations. */
char global_wad_allocation_source[25] = {
#include "data_inc/D_01F1FE80.inc"
};

u8 D_01F1FE99[7] = {0}; /* D_01F1FE99 */

/* Main archive loaded for transitions. */
char transition_wad_path[15] = {
#include "data_inc/D_01F1FEA0.inc"
};

u8 D_01F1FEAF[1] = {0}; /* D_01F1FEAF */

/* Additional archive loaded for transitions. */
char transition_wad_secondary_path[15] = {
#include "data_inc/D_01F1FEB0.inc"
};

u8 D_01F1FEBF[17] = {
#include "data_inc/D_01F1FEBF.inc"
};

/* Main player archive selected for the alternate type. */
char player_wad_alternate_path[15] = {
#include "data_inc/D_01F1FED0.inc"
};

u8 D_01F1FEDF[1] = {0}; /* D_01F1FEDF */

/* Secondary player archive selected for the alternate type. */
char player_wad_alternate_secondary_path[15] = {
#include "data_inc/D_01F1FEE0.inc"
};

u8 D_01F1FEEF[17] = {
#include "data_inc/D_01F1FEEF.inc"
};

/* Main player archive for the remaining types. */
char player_wad_default_path[15] = {
#include "data_inc/D_01F1FF00.inc"
};

u8 D_01F1FF0F[1] = {0}; /* D_01F1FF0F */

/* Secondary player archive for the remaining types. */
char player_wad_default_secondary_path[15] = {
#include "data_inc/D_01F1FF10.inc"
};

u8 D_01F1FF1F[1] = {0}; /* D_01F1FF1F */

/* Access mode used when reading the player archive header. */
char player_wad_open_mode[3] = {
#include "data_inc/D_01F1FF20.inc"
};

/* File opened during sound system initialization. */
char scream_init_path[17] = {
#include "data_inc/D_01F1FFB0.inc"
};

u8 D_01F1FFC1[7] = {0}; /* D_01F1FFC1 */

/* File access mode used during sound system initialization. */
char scream_init_mode[3] = {
#include "data_inc/D_01F1FFC8.inc"
};

u8 D_01F1FFCB[5] = {0}; /* D_01F1FFCB */

/* Suffix appended for the left audio channel. */
char atrac_left_suffix[7] = {
#include "data_inc/D_01F1FFD0.inc"
};

u8 D_01F1FFD7[1] = {0}; /* D_01F1FFD7 */

/* Suffix appended for the right audio channel. */
char atrac_right_suffix[7] = {
#include "data_inc/D_01F1FFD8.inc"
};

u8 D_01F1FFDF[289] = {
#include "data_inc/D_01F1FFDF.inc"
};

/* Source name used when allocating the display list database. */
char display_list_allocation_source[29] = {
#include "data_inc/D_01F20100.inc"
};

u8 D_01F2011D[3] = {0}; /* D_01F2011D */

u32 D_01F20120[66] = {
#include "data_inc/D_01F20120.inc"
};

u16 D_01F2026E[1] = {0}; /* D_01F2026E */

/* Printed when the sound reply markers are incomplete. */
char snd_reply_marker_message[82] = {
#include "data_inc/D_01F20270.inc"
};

u16 D_01F202C2[27] = {
#include "data_inc/D_01F202C2.inc"
};

u16 D_01F20312[179] = {
#include "data_inc/D_01F20312.inc"
};

/* Reports a pending disc request during a main processor bank load. */
char snd_ee_bank_busy_message[50] = {
#include "data_inc/D_01F20478.inc"
};

u16 D_01F204AA[59] = {
#include "data_inc/D_01F204AA.inc"
};

/* Reports a pending disc request during a remote bank load. */
char snd_iop_bank_busy_message[51] = {
#include "data_inc/D_01F20520.inc"
};

u8 D_01F20553[381] = {
#include "data_inc/D_01F20553.inc"
};

/* Reports an oversized synchronous sound command. */
char snd_sync_size_error[67] = {
#include "data_inc/D_01F206D0.inc"
};

u8 D_01F20713[5] = {0}; /* D_01F20713 */

u16 D_01F2073A[3] = {0}; /* D_01F2073A */

u32 D_01F207CC[9] = {
#include "data_inc/D_01F207CC.inc"
};

/* Table installed by the bad exception constructor. */
u32 bad_exception_vtable[6] = {
#include "data_inc/D_01F207F0.inc"
};

/* Table restored by the derived exception destructors. */
u32 exception_base_vtable[6] = {
#include "data_inc/D_01F20808.inc"
};

u8 D_01F2083B[5] = {0}; /* D_01F2083B */

u8 D_01F2084B[5] = {0}; /* D_01F2084B */

u32 D_01F20850[48] = {
#include "data_inc/D_01F20850.inc"
};

u16 D_01F2091A[3] = {0}; /* D_01F2091A */

u32 nothrow[2] = {0}; /* D_01F20920 */

u32 D_01F20928[6] = {
#include "data_inc/D_01F20928.inc"
};

/* Virtual table installed when constructing the class type info object. */
u32 boot_class_type_info_vtable[6] = {
#include "data_inc/D_01F20970.inc"
};

/* Virtual table installed when constructing the si type info object. */
u32 boot_si_type_info_vtable[6] = {
#include "data_inc/D_01F20988.inc"
};

/* Virtual table installed when constructing the user type info object. */
u32 boot_user_type_info_vtable[6] = {
#include "data_inc/D_01F209A0.inc"
};

/* Virtual table installed when constructing the bad typeid object. */
u32 boot_bad_typeid_vtable[6] = {
#include "data_inc/D_01F209B8.inc"
};

/* Virtual table installed when constructing the bad cast object. */
u32 boot_bad_cast_vtable[6] = {
#include "data_inc/D_01F209D0.inc"
};

/* Virtual table installed when constructing the type info object. */
u32 boot_type_info_vtable[4] = {
#include "data_inc/D_01F209E8.inc"
};

char D_01F20A80[8] = {
#include "data_inc/D_01F20A80.inc"
};

char D_01F20A88[8] = {
#include "data_inc/D_01F20A88.inc"
};

char D_01F20A90[8] = {
#include "data_inc/D_01F20A90.inc"
};

char D_01F20A98[8] = {
#include "data_inc/D_01F20A98.inc"
};

char D_01F20AA0[8] = {
#include "data_inc/D_01F20AA0.inc"
};

char D_01F20AA8[8] = {
#include "data_inc/D_01F20AA8.inc"
};

char D_01F20AB0[8] = {
#include "data_inc/D_01F20AB0.inc"
};

char D_01F20AB8[8] = {
#include "data_inc/D_01F20AB8.inc"
};

char D_01F20AC0[8] = {
#include "data_inc/D_01F20AC0.inc"
};

char D_01F20AC8[8] = {
#include "data_inc/D_01F20AC8.inc"
};

char D_01F20AD0[8] = {
#include "data_inc/D_01F20AD0.inc"
};

char D_01F20AD8[3] = {
#include "data_inc/D_01F20AD8.inc"
};

u8 D_01F20ADB[5] = {0}; /* D_01F20ADB */

char D_01F20AE0[3] = {
#include "data_inc/D_01F20AE0.inc"
};

u8 D_01F20AE3[5] = {0}; /* D_01F20AE3 */

char D_01F20AE8[3] = {
#include "data_inc/D_01F20AE8.inc"
};

u8 D_01F20AEB[5] = {0}; /* D_01F20AEB */

char D_01F20AF0[3] = {
#include "data_inc/D_01F20AF0.inc"
};

u8 D_01F20AF3[5] = {0}; /* D_01F20AF3 */

char D_01F20AF8[3] = {
#include "data_inc/D_01F20AF8.inc"
};

u8 D_01F20AFB[5] = {0}; /* D_01F20AFB */

char D_01F20B00[3] = {
#include "data_inc/D_01F20B00.inc"
};

u8 D_01F20B03[5] = {0}; /* D_01F20B03 */

/* Virtual table installed when constructing the array type info object. */
u32 boot_array_type_info_vtable[4] = {
#include "data_inc/D_01F20B08.inc"
};

/* Virtual table installed when constructing the ptmd type info object. */
u32 boot_ptmd_type_info_vtable[4] = {
#include "data_inc/D_01F20B18.inc"
};

/* Virtual table installed when constructing the ptmf type info object. */
u32 boot_ptmf_type_info_vtable[4] = {
#include "data_inc/D_01F20B28.inc"
};

/* Virtual table installed when constructing the func type info object. */
u32 boot_func_type_info_vtable[4] = {
#include "data_inc/D_01F20B38.inc"
};

/* Virtual table installed when constructing the builtin type info object. */
u32 boot_builtin_type_info_vtable[4] = {
#include "data_inc/D_01F20B48.inc"
};

/* Virtual table installed when constructing the attr type info object. */
u32 boot_attr_type_info_vtable[4] = {
#include "data_inc/D_01F20B58.inc"
};

/* Virtual table installed when constructing the pointer type info object. */
u32 boot_pointer_type_info_vtable[4] = {
#include "data_inc/D_01F20B68.inc"
};

/* Type name passed to the runtime descriptor for array type info. */
char boot_array_type_info_name[20] = {
#include "data_inc/D_01F20B78.inc"
};

u32 D_01F20B8C[1] = {0}; /* D_01F20B8C */

/* Type name passed to the runtime descriptor for ptmd type info. */
char boot_ptmd_type_info_name[19] = {
#include "data_inc/D_01F20B90.inc"
};

u8 D_01F20BA3[5] = {0}; /* D_01F20BA3 */

/* Type name passed to the runtime descriptor for ptmf type info. */
char boot_ptmf_type_info_name[19] = {
#include "data_inc/D_01F20BA8.inc"
};

u8 D_01F20BBB[5] = {0}; /* D_01F20BBB */

/* Type name passed to the runtime descriptor for func type info. */
char boot_func_type_info_name[19] = {
#include "data_inc/D_01F20BC0.inc"
};

u8 D_01F20BD3[5] = {0}; /* D_01F20BD3 */

/* Type name passed to the runtime descriptor for builtin type info. */
char boot_builtin_type_info_name[22] = {
#include "data_inc/D_01F20BD8.inc"
};

u16 D_01F20BEE[1] = {0}; /* D_01F20BEE */

/* Type name passed to the runtime descriptor for attr type info. */
char boot_attr_type_info_name[19] = {
#include "data_inc/D_01F20BF0.inc"
};

u8 D_01F20C03[5] = {0}; /* D_01F20C03 */

/* Type name passed to the runtime descriptor for pointer type info. */
char boot_pointer_type_info_name[22] = {
#include "data_inc/D_01F20C08.inc"
};

u16 D_01F20C1E[1] = {0}; /* D_01F20C1E */

u32 D_01F20C20[6] = {
#include "data_inc/D_01F20C20.inc"
};

u16 D_01F20C5E[1] = {0}; /* D_01F20C5E */

char D_01F20C60[22] = {
#include "data_inc/D_01F20C60.inc"
};

u16 D_01F20C76[5] = {0}; /* D_01F20C76 */

/* Printed when waiting to submit the drawing environment times out. */
char gs_draw_timeout_message[47] = {
#include "data_inc/D_01F20C80.inc"
};

u8 D_01F20CAF[1] = {0}; /* D_01F20CAF */

/* File read to compare the ROM date during display setup. */
char gs_rom_version_path[12] = {
#include "data_inc/D_01F20CB0.inc"
};

u32 D_01F20CBC[1] = {0}; /* D_01F20CBC */

u32 D_01F20CF4[1] = {0}; /* D_01F20CF4 */

u16 D_01F20D0E[1] = {0}; /* D_01F20D0E */

/* Channel flags read in reverse order during reset. */
s32 dma_channels_used[10] = {
#include "data_inc/D_01F20D10.inc"
};

/* Encoded source field indexed by the stall source setting. */
u8 dma_sts_bits[16] = {
#include "data_inc/D_01F20D38.inc"
};

/* Encoded destination field indexed by the stall destination setting. */
u8 dma_std_bits[16] = {
#include "data_inc/D_01F20D48.inc"
};

/* Encoded drain field indexed by the memory FIFO setting. */
u8 dma_mfd_bits[24] = {
#include "data_inc/D_01F20D58.inc"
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

/* Starts with the signed zero returned for a negative ordinate and positive infinite abscissa. */
f32 atan_negative_zero[4] = {
#include "data_inc/D_01F21070.inc"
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

/* Double precision infinity used for the large value result. */
u32 __infinity[2] = {
#include "data_inc/D_01F21730.inc"
};

/* Selects the math library error handling convention. */
s32 __fdlib_version[1] = {
#include "data_inc/D_01F21738.inc"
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

u8 D_01F217F9[47] = {
#include "data_inc/D_01F217F9.inc"
};

char D_01F21828[28] = {
#include "data_inc/D_01F21828.inc"
};

u32 D_01F21844[1] = {0}; /* D_01F21844 */

char D_01F21848[48] = {
#include "data_inc/D_01F21848.inc"
};

u32 D_01F21878[36] = {
#include "data_inc/D_01F21878.inc"
};

char D_01F21908[20] = {
#include "data_inc/D_01F21908.inc"
};

u32 D_01F2191C[287] = {
#include "data_inc/D_01F2191C.inc"
};

u32 D_01F21DAC[1] = {0}; /* D_01F21DAC */

u32 D_01F21E50[4] = {0}; /* D_01F21E50 */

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

u32 D_01F23F40[8] = {0}; /* D_01F23F40 */

u32 D_01F25F80[16] = {
#include "data_inc/D_01F25F80.inc"
};

char D_01F25FC0[8] = {
#include "data_inc/D_01F25FC0.inc"
};

u8 D_01F25FCB[5] = {0}; /* D_01F25FCB */

u16 D_01F25FD2[7] = {0}; /* D_01F25FD2 */

u32 D_01F25FE0[48] = {
#include "data_inc/D_01F25FE0.inc"
};

u8 D_01F260A5[3] = {0}; /* D_01F260A5 */

u8 D_01F260AF[1] = {0}; /* D_01F260AF */

u8 D_01F260B3[5] = {0}; /* D_01F260B3 */

u8 D_01F260BB[5] = {0}; /* D_01F260BB */

u8 D_01F260C3[5] = {0}; /* D_01F260C3 */

u8 D_01F260CB[5] = {0}; /* D_01F260CB */

u16 D_01F260D6[1] = {0}; /* D_01F260D6 */

u16 D_01F260DE[1] = {0}; /* D_01F260DE */

u8 D_01F260E7[1] = {0}; /* D_01F260E7 */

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

u32 D_01F26168[4] = {
#include "data_inc/D_01F26168.inc"
};

char D_01F26178[3] = {
#include "data_inc/D_01F26178.inc"
};

u8 D_01F2617B[21] = {
#include "data_inc/D_01F2617B.inc"
};

u8 D_01F26193[5] = {0}; /* D_01F26193 */

u32 D_01F261A0[6] = {
#include "data_inc/D_01F261A0.inc"
};

u16 D_01F261BA[19] = {
#include "data_inc/D_01F261BA.inc"
};

u32 D_01F261F4[1] = {0}; /* D_01F261F4 */

u16 D_01F261FE[1] = {0}; /* D_01F261FE */

u16 D_01F2620A[3] = {0}; /* D_01F2620A */

u8 D_01F26217[1] = {0}; /* D_01F26217 */

u8 D_01F26223[5] = {0}; /* D_01F26223 */

u16 D_01F2622A[3] = {0}; /* D_01F2622A */

u8 D_01F26233[5] = {0}; /* D_01F26233 */

u32 D_01F26238[4] = {
#include "data_inc/D_01F26238.inc"
};

char D_01F26248[19] = {
#include "data_inc/D_01F26248.inc"
};

u8 D_01F2625B[29] = {
#include "data_inc/D_01F2625B.inc"
};

u16 D_01F2627E[1] = {0}; /* D_01F2627E */

u16 D_01F26286[5] = {0}; /* D_01F26286 */

char D_01F26290[14] = {
#include "data_inc/D_01F26290.inc"
};

u16 D_01F2629E[1] = {0}; /* D_01F2629E */

u8 D_01F262A7[1] = {0}; /* D_01F262A7 */

u16 D_01F262AE[1] = {0}; /* D_01F262AE */

/* Partition suffix for the smallest supported size. */
char hdd_partition_suffix_128_mib[5] = {
#include "data_inc/D_01F262B0.inc"
};

u8 D_01F262B5[3] = {0}; /* D_01F262B5 */

/* Partition suffix for the second smallest supported size. */
char hdd_partition_suffix_256_mib[5] = {
#include "data_inc/D_01F262B8.inc"
};

u8 D_01F262BD[3] = {0}; /* D_01F262BD */

/* Partition suffix for the third smallest supported size. */
char hdd_partition_suffix_512_mib[5] = {
#include "data_inc/D_01F262C0.inc"
};

u8 D_01F262C5[3] = {0}; /* D_01F262C5 */

/* Partition suffix for the fourth smallest supported size. */
char hdd_partition_suffix_1024_mib[3] = {
#include "data_inc/D_01F262C8.inc"
};

u8 D_01F262CB[5] = {0}; /* D_01F262CB */

/* Partition suffix for the fifth smallest supported size. */
char hdd_partition_suffix_2048_mib[3] = {
#include "data_inc/D_01F262D0.inc"
};

u8 D_01F262D3[5] = {0}; /* D_01F262D3 */

/* Partition suffix for the sixth smallest supported size. */
char hdd_partition_suffix_4096_mib[3] = {
#include "data_inc/D_01F262D8.inc"
};

u8 D_01F262DB[5] = {0}; /* D_01F262DB */

/* Partition suffix for the seventh smallest supported size. */
char hdd_partition_suffix_8192_mib[3] = {
#include "data_inc/D_01F262E0.inc"
};

u8 D_01F262E3[5] = {0}; /* D_01F262E3 */

/* Partition suffix for the eighth smallest supported size. */
char hdd_partition_suffix_16384_mib[4] = {
#include "data_inc/D_01F262E8.inc"
};

u32 D_01F262EC[1] = {0}; /* D_01F262EC */

/* Partition suffix for the largest supported size. */
char hdd_partition_suffix_32768_mib[4] = {
#include "data_inc/D_01F262F0.inc"
};

u32 D_01F262F4[1] = {0}; /* D_01F262F4 */

u8 D_01F262FD[3] = {0}; /* D_01F262FD */

/* Suffix removed from the end of a disc entry name. */
char cdvdfs_version_suffix[3] = {
#include "data_inc/D_01F26300.inc"
};

u8 D_01F26303[5] = {0}; /* D_01F26303 */

u32 D_01F26308[2] = {0}; /* D_01F26308 */

u16 D_01F26312[3] = {0}; /* D_01F26312 */

u8 D_01F2631B[69] = {
#include "data_inc/D_01F2631B.inc"
};

/* Name used when creating the normal command semaphore. */
char cd_ncmd_sema_name[14] = {
#include "data_inc/D_01F26360.inc"
};

u16 D_01F2636E[1] = {0}; /* D_01F2636E */

/* Name used when creating the special command semaphore. */
char cd_scmd_sema_name[14] = {
#include "data_inc/D_01F26370.inc"
};

u16 D_01F2637E[1] = {0}; /* D_01F2637E */

/* Name used when creating the disc ready semaphore. */
char cd_rcmd_sema_name[14] = {
#include "data_inc/D_01F26380.inc"
};

u16 D_01F2638E[1] = {0}; /* D_01F2638E */

/* Name used when creating the callback semaphore. */
char cd_callback_sema_name[18] = {
#include "data_inc/D_01F26390.inc"
};

u16 D_01F263A2[59] = {
#include "data_inc/D_01F263A2.inc"
};

/* Reports the requested and previous normal commands. */
char cd_ncmd_busy_format[39] = {
#include "data_inc/D_01F26418.inc"
};

u8 D_01F2643F[1] = {0}; /* D_01F2643F */

/* Reports a failure to bind the normal command service. */
char cd_ncmd_bind_error[24] = {
#include "data_inc/D_01F26440.inc"
};

/* Printed before waiting for normal command completion. */
char cd_sync_message[12] = {
#include "data_inc/D_01F26458.inc"
};

u32 D_01F26464[1] = {0}; /* D_01F26464 */

/* Printed before waiting for special command completion. */
char cd_sync_special_message[12] = {
#include "data_inc/D_01F26468.inc"
};

u32 D_01F26474[1] = {0}; /* D_01F26474 */

/* Reports the requested and previous special commands. */
char cd_scmd_busy_format[39] = {
#include "data_inc/D_01F26478.inc"
};

u8 D_01F2649F[1] = {0}; /* D_01F2649F */

/* Reports a failure to bind the special command service. */
char cd_scmd_bind_error[24] = {
#include "data_inc/D_01F264A0.inc"
};

u16 D_01F264E6[1] = {0}; /* D_01F264E6 */

/* Marks entry to the old disc ready path. */
char cd_old_ready_message[20] = {
#include "data_inc/D_01F264E8.inc"
};

u32 D_01F264FC[1] = {0}; /* D_01F264FC */

/* Reports a disc ready service binding error. */
char cd_ready_bind_error[30] = {
#include "data_inc/D_01F26500.inc"
};

u16 D_01F2651E[1] = {0}; /* D_01F2651E */

/* Marks completion of a disc ready check. */
char cd_ready_end_message[17] = {
#include "data_inc/D_01F26520.inc"
};

u8 D_01F26531[7] = {0}; /* D_01F26531 */

/* Marks entry to the disc ready check. */
char cd_ready_start_message[20] = {
#include "data_inc/D_01F26538.inc"
};

u32 D_01F2654C[1] = {0}; /* D_01F2654C */

u8 D_01F26561[7] = {0}; /* D_01F26561 */

u32 D_01F26574[11] = {
#include "data_inc/D_01F26574.inc"
};

/* Name used when creating the memory card command semaphore. */
char mc_command_sema_name[16] = {
#include "data_inc/D_01F265A0.inc"
};

/* Name used when creating the memory card completion semaphore. */
char mc_sync_sema_name[17] = {
#include "data_inc/D_01F265B0.inc"
};

u8 D_01F265C1[7] = {0}; /* D_01F265C1 */

/* Printed when binding the memory card service fails. */
char mc_bind_error[19] = {
#include "data_inc/D_01F265C8.inc"
};

u8 D_01F265DB[5] = {0}; /* D_01F265DB */

/* Printed when waiting for the memory card service times out. */
char mc_bind_timeout[30] = {
#include "data_inc/D_01F265E0.inc"
};

u16 D_01F265FE[1] = {0}; /* D_01F265FE */

/* Reports failure of the first memory card version check. */
char mc_first_version_error[38] = {
#include "data_inc/D_01F26600.inc"
};

u16 D_01F26626[1] = {0}; /* D_01F26626 */

/* Reports failure of the second memory card version check. */
char mc_second_version_error[37] = {
#include "data_inc/D_01F26628.inc"
};

u8 D_01F2664D[35] = {
#include "data_inc/D_01F2664D.inc"
};

/* Name passed to the memory card thread creation routine. */
char mc_thread_name[23] = {
#include "data_inc/D_01F26670.inc"
};

u8 D_01F26687[1] = {0}; /* D_01F26687 */

char D_01F26688[35] = {
#include "data_inc/D_01F26688.inc"
};

u8 D_01F266AB[69] = {
#include "data_inc/D_01F266AB.inc"
};

/* File opened to read the system identifier. */
char scf_identifier_path[12] = {
#include "data_inc/D_01F266F0.inc"
};

u32 D_01F266FC[1] = {0}; /* D_01F266FC */

u32 D_01F26700[8] = {
#include "data_inc/D_01F26700.inc"
};

u32 D_01F26720[284] = {
#include "data_inc/D_01F26720.inc"
};

/* Prints the assertion and its source location to standard error. */
char assert_failure_format[43] = {
#include "data_inc/D_01F26B90.inc"
};

u8 D_01F26BBB[5] = {0}; /* D_01F26BBB */

char D_01F26BC0[7] = {
#include "data_inc/D_01F26BC0.inc"
};

u8 D_01F26BC7[57] = {
#include "data_inc/D_01F26BC7.inc"
};

u32 D_01F26C00[48] = {
#include "data_inc/D_01F26C00.inc"
};

char D_01F26CC0[5] = {
#include "data_inc/D_01F26CC0.inc"
};

u8 D_01F26CC5[27] = {
#include "data_inc/D_01F26CC5.inc"
};

u32 D_01F26CE0[36] = {
#include "data_inc/D_01F26CE0.inc"
};

char D_01F26D70[49] = {
#include "data_inc/D_01F26D70.inc"
};

u8 D_01F26DA1[447] = {
#include "data_inc/D_01F26DA1.inc"
};

char D_01F26F60[49] = {
#include "data_inc/D_01F26F60.inc"
};

u8 D_01F26F91[447] = {
#include "data_inc/D_01F26F91.inc"
};

u8 _ctype_[1] = {0}; /* D_01F27150 */

/* Flags indexed by character for number parsing and case conversion. */
u8 libc_character_classes[263] = {
#include "data_inc/D_01F27151.inc"
};

/* Address returned by the locale conversion routine. */
u32 libc_locale_storage[26] = {
#include "data_inc/D_01F27258.inc"
};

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

/* Written when the pushback buffer is full. */
char ungetc_full_message[68] = {
#include "data_inc/D_01F27368.inc"
};

u32 D_01F273AC[1] = {0}; /* D_01F273AC */

/* Factors used for the low bits of the power of five. */
s32 mprec_small_powers_of_five[4] = {
#include "data_inc/D_01F273B0.inc"
};

char D_01F274D8[34] = {
#include "data_inc/D_01F274D8.inc"
};

u16 D_01F274FA[3] = {0}; /* D_01F274FA */

/* Name shared by the helper semaphore and thread. */
char kernel_helper_name[19] = {
#include "data_inc/D_01F27500.inc"
};

u8 D_01F27513[29] = {
#include "data_inc/D_01F27513.inc"
};

char D_01F27530[37] = {
#include "data_inc/D_01F27530.inc"
};

u8 D_01F27555[75] = {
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

u16 D_01F277AE[1] = {0}; /* D_01F277AE */

u16 D_01F277BE[1] = {0}; /* D_01F277BE */

/* Name used when creating the file slot semaphore. */
char fs_slot_sema_name[16] = {
#include "data_inc/D_01F277C0.inc"
};

/* Name used when creating the file request queue semaphore. */
char fs_queue_sema_name[16] = {
#include "data_inc/D_01F277D0.inc"
};

u32 D_01F277E0[26] = {
#include "data_inc/D_01F277E0.inc"
};

char D_01F27848[16] = {
#include "data_inc/D_01F27848.inc"
};

char D_01F27858[8] = {
#include "data_inc/D_01F27858.inc"
};

/* Semaphore name for the open request. */
char fs_open_sema_name[17] = {
#include "data_inc/D_01F27860.inc"
};

u8 D_01F27871[7] = {0}; /* D_01F27871 */

/* Semaphore name for the close request. */
char fs_close_sema_name[18] = {
#include "data_inc/D_01F27878.inc"
};

u16 D_01F2788A[3] = {0}; /* D_01F2788A */

u16 D_01F278A2[3] = {0}; /* D_01F278A2 */

u8 D_01F278B9[7] = {0}; /* D_01F278B9 */

u16 D_01F278D2[15] = {
#include "data_inc/D_01F278D2.inc"
};

/* Semaphore name for the extended control request. */
char fs_ioctl_sema_name[19] = {
#include "data_inc/D_01F278F0.inc"
};

u8 D_01F27903[5] = {0}; /* D_01F27903 */

char D_01F27908[18] = {
#include "data_inc/D_01F27908.inc"
};

u16 D_01F2791A[3] = {0}; /* D_01F2791A */

/* Semaphore name for the directory creation request. */
char fs_mkdir_sema_name[18] = {
#include "data_inc/D_01F27920.inc"
};

u16 D_01F27932[3] = {0}; /* D_01F27932 */

u8 D_01F2794B[29] = {
#include "data_inc/D_01F2794B.inc"
};

u8 D_01F2797B[5] = {0}; /* D_01F2797B */

u16 D_01F27992[3] = {0}; /* D_01F27992 */

/* Semaphore name for the status query request. */
char fs_get_status_sema_name[20] = {
#include "data_inc/D_01F27998.inc"
};

u32 D_01F279AC[1] = {0}; /* D_01F279AC */

u8 D_01F279C3[5] = {0}; /* D_01F279C3 */

u8 D_01F279DB[5] = {0}; /* D_01F279DB */

/* Semaphore name for the sync request. */
char fs_sync_sema_name[17] = {
#include "data_inc/D_01F279E0.inc"
};

u8 D_01F279F1[7] = {0}; /* D_01F279F1 */

u16 D_01F27A0A[3] = {0}; /* D_01F27A0A */

u32 D_01F27A24[1] = {0}; /* D_01F27A24 */

/* Semaphore name for the device control request. */
char fs_device_control_sema_name[19] = {
#include "data_inc/D_01F27A28.inc"
};

u8 D_01F27A3B[69] = {
#include "data_inc/D_01F27A3B.inc"
};

/* Prefix used to construct the reboot argument. */
char sif_reboot_prefix[11] = {
#include "data_inc/D_01F27A80.inc"
};

u8 D_01F27A8B[5] = {0}; /* D_01F27A8B */

/* Reports the image supplied for reboot. */
char sif_reboot_format[25] = {
#include "data_inc/D_01F27A90.inc"
};

u8 D_01F27AA9[7] = {0}; /* D_01F27AA9 */

/* Name supplied when creating the allocator semaphore. */
char malloc_sema_name[14] = {
#include "data_inc/D_01F27AB0.inc"
};

u16 D_01F27ABE[1] = {0}; /* D_01F27ABE */

/* Name supplied when creating the exception semaphore. */
char exception_sema_name[16] = {
#include "data_inc/D_01F27AC0.inc"
};

u32 D_01F27AD0[34] = {
#include "data_inc/D_01F27AD0.inc"
};

u32 D_01F27B58[64] = {
#include "data_inc/D_01F27B58.inc"
};

u32 D_01F27C58[64] = {
#include "data_inc/D_01F27C58.inc"
};

u32 D_01F27D58[64] = {
#include "data_inc/D_01F27D58.inc"
};

u32 D_01F27E58[64] = {
#include "data_inc/D_01F27E58.inc"
};

u32 D_01F27F80[68] = {
#include "data_inc/D_01F27F80.inc"
};

u32 D_PAL_01EDC000[2] = {
#include "data_inc/D_PAL_01EDC000.inc"
};

char D_PAL_01F1BE80[10] = {
#include "data_inc/D_PAL_01F1BE80.inc"
};

u8 D_PAL_01F26BC7[57] = {
#include "data_inc/D_PAL_01F26BC7.inc"
};

u8 D_PAL_01F26DA1[447] = {
#include "data_inc/D_PAL_01F26DA1.inc"
};
