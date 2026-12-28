/* Address advanced as each global destructor is called. */
u32 global_destructor_cursor[1] = {
#include "data_inc/D_L01_00209950.inc"
};

u32 module_frame_records_0[18] = {
#include "data_inc/D_L01_00209954.inc"
};

/* Function address used to obtain the exception context. */
u32 exception_context_getter[1] = {
#include "data_inc/D_L01_002099E8.inc"
};

u32 module_frame_records_1[380] = {
#include "data_inc/D_L01_002099EC.inc"
};

u32 module_frame_records_2[228] = {
#include "data_inc/D_L01_00209FE0.inc"
};

/* Allocation failure handler exchanged by the setter. */
u32 __new_handler[1] = {0}; /* D_L01_0020A370 */

ModuleFrameGroup module_frame_group[1] = {
#include "data_inc/D_L01_0020A374.inc"
};

FrameInfoPrefix scalar_new_frame_prefix[1] = {
#include "data_inc/D_L01_0020A414.inc"
};

u32 D_L01_0020A420[1] = {
#include "data_inc/D_L01_0020A420.inc"
};

u32 scalar_new_frame_tail[17] = {
#include "data_inc/D_L01_0020A424.inc"
};

u32 module_frame_records_3[225] = {
#include "data_inc/D_L01_0020A468.inc"
};

u32 D_L01_0020A7EC[1] = {0}; /* D_L01_0020A7EC */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_void_type_info[1] = {0}; /* D_L01_0020A7F0 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_long_long_type_info[1] = {0}; /* D_L01_0020A7F8 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_long_type_info[1] = {0}; /* D_L01_0020A800 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_int_type_info[1] = {0}; /* D_L01_0020A808 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_short_type_info[1] = {0}; /* D_L01_0020A810 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_bool_type_info[1] = {0}; /* D_L01_0020A818 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_char_type_info[1] = {0}; /* D_L01_0020A820 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_wchar_type_info[1] = {0}; /* D_L01_0020A828 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_long_double_type_info[1] = {0}; /* D_L01_0020A830 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_double_type_info[1] = {0}; /* D_L01_0020A838 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_float_type_info[1] = {0}; /* D_L01_0020A840 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_unsigned_int_type_info[1] = {0}; /* D_L01_0020A848 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_unsigned_long_type_info[1] = {0}; /* D_L01_0020A850 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_unsigned_long_long_type_info[1] = {0}; /* D_L01_0020A858 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_unsigned_short_type_info[1] = {0}; /* D_L01_0020A860 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_unsigned_char_type_info[1] = {0}; /* D_L01_0020A868 */

/* Pair of addresses initialized on first access and returned together. */
LazyPointerPair rtti_signed_char_type_info[1] = {0}; /* D_L01_0020A870 */

u32 module_frame_records_4[286] = {
#include "data_inc/D_L01_0020A878.inc"
};

/* Constructor addresses called in reverse order after reading the count. */
u32 global_constructor_list[] = {
#include "data_inc/D_L01_0020ACF0.inc"
};

u32 module_destructor_list[] = {
#include "data_inc/D_L01_0020B36C.inc"
};

u32 D_L01_0020B370[4] = {
#include "data_inc/D_L01_0020B370.inc"
};

/* Table supplied to frame registration and deregistration. */
u32 module_frame_table[] = {
#include "data_inc/D_L01_0020B380.inc"
};

u32 D_L01_0020B388[1] = {
#include "data_inc/D_L01_0020B388.inc"
};

u32 D_L01_0020B38C[1] = {
#include "data_inc/D_L01_0020B38C.inc"
};

u32 D_L01_0020B390[1] = {
#include "data_inc/D_L01_0020B390.inc"
};

u32 D_L01_0020B394[1] = {
#include "data_inc/D_L01_0020B394.inc"
};

u32 D_L01_0020B398[1] = {
#include "data_inc/D_L01_0020B398.inc"
};

u32 D_L01_0020B39C[1] = {
#include "data_inc/D_L01_0020B39C.inc"
};

/* Object setup installs this table address. */
ExceptionVirtualSlot module_bad_exception_vtable[3] = {
#include "data_inc/D_L01_0022B2B0.inc"
};

/* Object setup installs this table address. */
ExceptionVirtualSlot module_exception_base_vtable[3] = {
#include "data_inc/D_L01_0022B2C8.inc"
};

/* Type name supplied when building the derived exception descriptor. */
char bad_exception_type_name[16] = {
#include "data_inc/D_L01_0022B2E0.inc"
};

/* Type name supplied when building the base exception descriptor. */
char exception_type_name[11] = {
#include "data_inc/D_L01_0022B2F0.inc"
};

u8 D_L01_0022B2FB[5] = {0}; /* D_L01_0022B2FB */

/* Frame parsing compares the augmentation name against an empty string. */
char cie_empty_augmentation[8] = {0}; /* D_L01_0022B300 */

/* Frame parsing checks this alternate augmentation name. */
char cie_eh_augmentation[3] = {
#include "data_inc/D_L01_0022B308.inc"
};

/* Message returned by the allocation exception accessor. */
char bad_alloc_message[10] = {
#include "data_inc/D_L01_0022B3D0.inc"
};

u16 D_L01_0022B3DA[3] = {0}; /* D_L01_0022B3DA */

u32 D_L01_0022B3E0[2] = {0}; /* D_L01_0022B3E0 */

TypeMethodSlot allocation_exception_vtable[3] = {
#include "data_inc/D_L01_0022B3E8.inc"
};

/* Text passed with the output buffer and cached value. */
char allocation_exception_type_name[11] = {
#include "data_inc/D_L01_0022B400.inc"
};

char D_L01_0022B40B[37] = {
#include "data_inc/D_L01_0022B40B.inc"
};

/* Installed as the table pointer during object setup. */
u32 rtti_class_table[6] = {
#include "data_inc/D_L01_0022B430.inc"
};

/* Installed as the table pointer during object setup. */
u32 rtti_si_table[6] = {
#include "data_inc/D_L01_0022B448.inc"
};

/* Installed as the table pointer during object setup. */
VirtualMethod rtti_user_table[3] = {
#include "data_inc/D_L01_0022B460.inc"
};

/* Installed as the table pointer during object setup. */
VirtualMethod rtti_bad_typeid_table[3] = {
#include "data_inc/D_L01_0022B478.inc"
};

/* Installed as the table pointer during object setup. */
VirtualMethod rtti_bad_cast_table[3] = {
#include "data_inc/D_L01_0022B490.inc"
};

/* Object setup installs this table address. */
VirtualMethod rtti_type_info_table[2] = {
#include "data_inc/D_L01_0022B4A8.inc"
};

/* Type name used to initialize the runtime type descriptor. */
char rtti_class_name[20] = {
#include "data_inc/D_L01_0022B4B8.inc"
};

u32 D_L01_0022B4CC[1] = {0}; /* D_L01_0022B4CC */

/* Type name used to initialize the runtime type descriptor. */
char rtti_si_name[17] = {
#include "data_inc/D_L01_0022B4D0.inc"
};

u8 D_L01_0022B4E1[7] = {0}; /* D_L01_0022B4E1 */

/* Type name used to initialize the runtime type descriptor. */
char rtti_user_name[19] = {
#include "data_inc/D_L01_0022B4E8.inc"
};

u8 D_L01_0022B4FB[5] = {0}; /* D_L01_0022B4FB */

/* Type name used to initialize the runtime type descriptor. */
char rtti_bad_typeid_name[13] = {
#include "data_inc/D_L01_0022B500.inc"
};

u8 D_L01_0022B50D[3] = {0}; /* D_L01_0022B50D */

/* Type name used to initialize the runtime type descriptor. */
char rtti_bad_cast_name[10] = {
#include "data_inc/D_L01_0022B510.inc"
};

u16 D_L01_0022B51A[3] = {0}; /* D_L01_0022B51A */

/* Type name used to initialize the runtime type descriptor. */
char rtti_type_info_name[11] = {
#include "data_inc/D_L01_0022B520.inc"
};

u8 D_L01_0022B52B[21] = {
#include "data_inc/D_L01_0022B52B.inc"
};

/* Encoded name stored in the built in type descriptor. */
char rtti_void_name[2] = {
#include "data_inc/D_L01_0022B540.inc"
};

u16 D_L01_0022B542[3] = {0}; /* D_L01_0022B542 */

/* Encoded name stored in the built in type descriptor. */
char rtti_long_long_name[2] = {
#include "data_inc/D_L01_0022B548.inc"
};

u16 D_L01_0022B54A[3] = {0}; /* D_L01_0022B54A */

/* Encoded name stored in the built in type descriptor. */
char rtti_long_name[2] = {
#include "data_inc/D_L01_0022B550.inc"
};

u16 D_L01_0022B552[3] = {0}; /* D_L01_0022B552 */

/* Encoded name stored in the built in type descriptor. */
char rtti_int_name[2] = {
#include "data_inc/D_L01_0022B558.inc"
};

u16 D_L01_0022B55A[3] = {0}; /* D_L01_0022B55A */

/* Encoded name stored in the built in type descriptor. */
char rtti_short_name[2] = {
#include "data_inc/D_L01_0022B560.inc"
};

u16 D_L01_0022B562[3] = {0}; /* D_L01_0022B562 */

/* Encoded name stored in the built in type descriptor. */
char rtti_bool_name[2] = {
#include "data_inc/D_L01_0022B568.inc"
};

u16 D_L01_0022B56A[3] = {0}; /* D_L01_0022B56A */

/* Encoded name stored in the built in type descriptor. */
char rtti_char_name[2] = {
#include "data_inc/D_L01_0022B570.inc"
};

u16 D_L01_0022B572[3] = {0}; /* D_L01_0022B572 */

/* Encoded name stored in the built in type descriptor. */
char rtti_wchar_name[2] = {
#include "data_inc/D_L01_0022B578.inc"
};

u16 D_L01_0022B57A[3] = {0}; /* D_L01_0022B57A */

/* Encoded name stored in the built in type descriptor. */
char rtti_long_double_name[2] = {
#include "data_inc/D_L01_0022B580.inc"
};

u16 D_L01_0022B582[3] = {0}; /* D_L01_0022B582 */

/* Encoded name stored in the built in type descriptor. */
char rtti_double_name[2] = {
#include "data_inc/D_L01_0022B588.inc"
};

u16 D_L01_0022B58A[3] = {0}; /* D_L01_0022B58A */

/* Encoded name stored in the built in type descriptor. */
char rtti_float_name[2] = {
#include "data_inc/D_L01_0022B590.inc"
};

u16 D_L01_0022B592[3] = {0}; /* D_L01_0022B592 */

/* Encoded name stored in the built in type descriptor. */
char rtti_unsigned_int_name[3] = {
#include "data_inc/D_L01_0022B598.inc"
};

u8 D_L01_0022B59B[5] = {0}; /* D_L01_0022B59B */

/* Encoded name stored in the built in type descriptor. */
char rtti_unsigned_long_name[3] = {
#include "data_inc/D_L01_0022B5A0.inc"
};

u8 D_L01_0022B5A3[5] = {0}; /* D_L01_0022B5A3 */

/* Encoded name stored in the built in type descriptor. */
char rtti_unsigned_long_long_name[3] = {
#include "data_inc/D_L01_0022B5A8.inc"
};

u8 D_L01_0022B5AB[5] = {0}; /* D_L01_0022B5AB */

/* Encoded name stored in the built in type descriptor. */
char rtti_unsigned_short_name[3] = {
#include "data_inc/D_L01_0022B5B0.inc"
};

u8 D_L01_0022B5B3[5] = {0}; /* D_L01_0022B5B3 */

/* Encoded name stored in the built in type descriptor. */
char rtti_unsigned_char_name[3] = {
#include "data_inc/D_L01_0022B5B8.inc"
};

u8 D_L01_0022B5BB[5] = {0}; /* D_L01_0022B5BB */

/* Encoded name stored in the built in type descriptor. */
char rtti_signed_char_name[3] = {
#include "data_inc/D_L01_0022B5C0.inc"
};

u8 D_L01_0022B5C3[5] = {0}; /* D_L01_0022B5C3 */

/* Stored beside the type name when constructing the descriptor. */
VirtualMethod rtti_array_table[2] = {
#include "data_inc/D_L01_0022B5C8.inc"
};

/* Stored beside the type name when constructing the descriptor. */
VirtualMethod rtti_ptmd_table[2] = {
#include "data_inc/D_L01_0022B5D8.inc"
};

/* Stored beside the type name when constructing the descriptor. */
VirtualMethod rtti_ptmf_table[2] = {
#include "data_inc/D_L01_0022B5E8.inc"
};

/* Stored beside the type name when constructing the descriptor. */
VirtualMethod rtti_func_table[2] = {
#include "data_inc/D_L01_0022B5F8.inc"
};

/* Shared table pointer stored with each built in type name. */
s32 rtti_builtin_table[4] = {
#include "data_inc/D_L01_0022B608.inc"
};

/* Stored beside the type name when constructing the descriptor. */
u32 rtti_attr_table[4] = {
#include "data_inc/D_L01_0022B618.inc"
};

/* Stored beside the type name when constructing the descriptor. */
VirtualMethod rtti_pointer_table[2] = {
#include "data_inc/D_L01_0022B628.inc"
};

/* Type name passed to the derived type descriptor initializer. */
char rtti_array_name[20] = {
#include "data_inc/D_L01_0022B638.inc"
};

u32 D_L01_0022B64C[1] = {0}; /* D_L01_0022B64C */

/* Type name passed to the derived type descriptor initializer. */
char rtti_ptmd_name[19] = {
#include "data_inc/D_L01_0022B650.inc"
};

u8 D_L01_0022B663[5] = {0}; /* D_L01_0022B663 */

/* Type name passed to the derived type descriptor initializer. */
char rtti_ptmf_name[19] = {
#include "data_inc/D_L01_0022B668.inc"
};

u8 D_L01_0022B67B[5] = {0}; /* D_L01_0022B67B */

/* Type name passed to the derived type descriptor initializer. */
char rtti_func_name[19] = {
#include "data_inc/D_L01_0022B680.inc"
};

u8 D_L01_0022B693[5] = {0}; /* D_L01_0022B693 */

/* Type name passed to the derived type descriptor initializer. */
char rtti_builtin_name[22] = {
#include "data_inc/D_L01_0022B698.inc"
};

u16 D_L01_0022B6AE[1] = {0}; /* D_L01_0022B6AE */

/* Type name passed to the derived type descriptor initializer. */
char rtti_attr_name[19] = {
#include "data_inc/D_L01_0022B6B0.inc"
};

u8 D_L01_0022B6C3[5] = {0}; /* D_L01_0022B6C3 */

/* Type name passed to the derived type descriptor initializer. */
char rtti_pointer_name[22] = {
#include "data_inc/D_L01_0022B6C8.inc"
};

u16 D_L01_0022B6DE[17] = {0}; /* D_L01_0022B6DE */

DeleteExceptionTable builtin_delete_exception_table[1] = {
#include "data_inc/D_L01_0022B700.inc"
};

ExceptionTable11 array_new_exception_table[1] = {
#include "data_inc/D_L01_0022B73C.inc"
};

u32 module_frame_auxiliary_data_2[] = {
#include "data_inc/D_L01_0022B770.inc"
};

ExceptionTable20 runtime_throw_exception_table[1] = {
#include "data_inc/D_L01_0022B774.inc"
};

NewExceptionTable scalar_new_exception_table[1] = {
#include "data_inc/D_L01_0022B7CC.inc"
};

u32 D_L02_0022034C[1] = {
#include "data_inc/D_L02_0022034C.inc"
};

u8 D_L02_002427F3[5] = {0}; /* D_L02_002427F3 */

u32 D_L02_002427F8[2] = {0}; /* D_L02_002427F8 */

u32 D_L03_002242AC[1] = {
#include "data_inc/D_L03_002242AC.inc"
};

u16 D_L04_00245EEE[9] = {0}; /* D_L04_00245EEE */

u32 D_L05_001FA2C0[1] = {
#include "data_inc/D_L05_001FA2C0.inc"
};

u16 D_L06_0021842E[41] = {0}; /* D_L06_0021842E */

u32 D_L07_002200B8[1] = {
#include "data_inc/D_L07_002200B8.inc"
};

u16 D_L07_00240FBE[33] = {0}; /* D_L07_00240FBE */

u32 D_L09_001F4FE4[1] = {
#include "data_inc/D_L09_001F4FE4.inc"
};

u16 D_L09_00212E4E[25] = {0}; /* D_L09_00212E4E */

u16 D_L10_00234A9E[49] = {0}; /* D_L10_00234A9E */

u32 D_L15_0015FB58[1] = {
#include "data_inc/D_L15_0015FB58.inc"
};

u16 D_L15_0017380E[57] = {0}; /* D_L15_0017380E */

u32 D_L16_001C0304[1] = {
#include "data_inc/D_L16_001C0304.inc"
};

u32 D_L17_001B3798[1] = {
#include "data_inc/D_L17_001B3798.inc"
};

u16 D_L19_001DA57E[1] = {0}; /* D_L19_001DA57E */

u32 D_L20_0012137C[1] = {
#include "data_inc/D_L20_0012137C.inc"
};

u32 D_L24_001DC154[1] = {
#include "data_inc/D_L24_001DC154.inc"
};

u32 D_PAL_L01_0020C748[1] = {
#include "data_inc/D_PAL_L01_0020C748.inc"
};
