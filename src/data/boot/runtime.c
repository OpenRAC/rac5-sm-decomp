/* The converter looks up punctuation and space by adjusted character index. */
AsciiSpecialEntry ascii_special[34] = {
#include "data_inc/D_01EF5C08.inc"
};

/* The converter adds the character offset to the base for digits or letters. */
AsciiRangeEntry ascii_sjis_ranges[4] = {
#include "data_inc/D_01EF5C90.inc"
};

/* Frame completion subtracts the leading timestamp before replacing it. */
FrameTimeData previous_frame_time[1] = {
#include "data_inc/D_01EF5CC8.inc"
};

/* Advanced before each call through the global destructor list. */
u32 boot_global_destructor_cursor[1] = {
#include "data_inc/D_01EF6AF8.inc"
};

/* Exception handlers call this function to obtain their current context. */
u32 boot_exception_context_getter[1] = {
#include "data_inc/D_01EF6B90.inc"
};

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiv[1] = {0}; /* D_01EF7998 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tix[1] = {0}; /* D_01EF79A0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __til[1] = {0}; /* D_01EF79A8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tii[1] = {0}; /* D_01EF79B0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tis[1] = {0}; /* D_01EF79B8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tib[1] = {0}; /* D_01EF79C0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tic[1] = {0}; /* D_01EF79C8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiw[1] = {0}; /* D_01EF79D0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tir[1] = {0}; /* D_01EF79D8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tid[1] = {0}; /* D_01EF79E0 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tif[1] = {0}; /* D_01EF79E8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUl[1] = {0}; /* D_01EF79F8 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUx[1] = {0}; /* D_01EF7A00 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUs[1] = {0}; /* D_01EF7A08 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUc[1] = {0}; /* D_01EF7A10 */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiSc[1] = {0}; /* D_01EF7A18 */

/* Module registration fills vacant entries or extends the checked record count. */
LoadedModuleRegistry SN_LOADED_RELMODS[1] = {
#include "data_inc/D_01EF7E98.inc"
};

/* Selects the notification path on module load and unload. */
s32 notify[1] = {0}; /* D_01EFAEA0 */

/* Points to the current C library state including the error stream. */
u32 _impure_ptr[1] = {
#include "data_inc/D_01EFE72C.inc"
};

u32 D_01EFE730[108] = {
#include "data_inc/D_01EFE730.inc"
};

u32 D_01EFE8E0[108] = {
#include "data_inc/D_01EFE8E0.inc"
};

/* Thread identifier compared on recursive allocator lock entry. */
s32 malloc_lock_owner[1] = {
#include "data_inc/D_01EFEA90.inc"
};

/* Nested allocator locks held by the owning thread. */
s32 malloc_lock_depth[1] = {0}; /* D_01EFEA94 */

/* Allocator bin links used when allocating and freeing chunks. */
u32 __malloc_av_[258] = {
#include "data_inc/D_01EFEAD0.inc"
};

/* Free space threshold for trimming the heap. */
u32 __malloc_trim_threshold[2] = {
#include "data_inc/D_01EFEED8.inc"
};

/* Extra space requested when growing or trimming the heap. */
u32 __malloc_top_pad[2] = {0}; /* D_01EFEEE0 */

/* First break address recorded by the allocator. */
u32 __malloc_sbrk_base[1] = {
#include "data_inc/D_01EFEEE8.inc"
};

u32 D_01EFEEEC[1] = {0}; /* D_01EFEEEC */

/* Peak amount of memory obtained by extending the break. */
u32 __malloc_max_sbrked_mem[2] = {0}; /* D_01EFEEF0 */

/* Peak total memory recorded on heap growth. */
u32 __malloc_max_total_mem[2] = {0}; /* D_01EFEEF8 */

/* Allocator statistics with the arena size in the first word. */
AllocatorInfo __malloc_current_mallinfo[1] = {0}; /* D_01EFEF00 */

/* Byte limit for decoding a multibyte format character. */
s32 __mb_cur_max[1] = {
#include "data_inc/D_01EFEF28.inc"
};

u32 D_01EFEF2C[1] = {0}; /* D_01EFEF2C */

/* Built in signature compared with file and module service replies. */
u8 iop_builtin_signature[4] = {
#include "data_inc/D_01EFEF3C.inc"
};

/* Constructor list traversed at program startup. */
u32 __CTOR_LIST__[48] = {
#include "data_inc/D_01F0060C.inc"
};

/* Destructor list used at program termination. */
u32 __DTOR_LIST__[5] = {
#include "data_inc/D_01F006CC.inc"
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

/* Text compared with the common frame augmentation before reading alignment. */
char unwind_basic_augmentation[8] = {0}; /* D_01F20840 */

/* Marks a frame augmentation carrying an exception table pointer. */
char unwind_table_augmentation[3] = {
#include "data_inc/D_01F20848.inc"
};

VirtualMethod bad_alloc_virtual_entries[3] = {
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

/* Starts with the signed zero returned for a negative ordinate and positive infinite abscissa. */
f32 atan_negative_zero[4] = {
#include "data_inc/D_01F21070.inc"
};

/* Double precision infinity used for the large value result. */
u32 __infinity[2] = {
#include "data_inc/D_01F21730.inc"
};

/* Selects the math library error handling convention. */
s32 __fdlib_version[1] = {
#include "data_inc/D_01F21738.inc"
};

BootDispatchTable46 strtod_switch_targets[1] = {
#include "data_inc/D_01F26C00.inc"
};

u8 _ctype_[1] = {0}; /* D_01F27150 */

/* Flags indexed by character for number parsing and case conversion. */
u8 libc_character_classes[263] = {
#include "data_inc/D_01F27151.inc"
};

/* Address returned by the locale conversion routine. */
u32 libc_locale[26] = {
#include "data_inc/D_01F27258.inc"
};

/* Double precision infinity used during string conversion. */
u32 sn___infinity[2] = {
#include "data_inc/D_01F27360.inc"
};

/* Decimal powers used to scale the parsed mantissa. */
u32 __mprec_tens[50] = {
#include "data_inc/D_01F273C0.inc"
};

/* Large positive powers used for decimal exponent scaling. */
u32 __mprec_bigtens[10] = {
#include "data_inc/D_01F27488.inc"
};

/* Small powers used for negative decimal exponents. */
u32 __mprec_tinytens[10] = {
#include "data_inc/D_01F274B0.inc"
};

char D_01F274D8[34] = {
#include "data_inc/D_01F274D8.inc"
};

/* Name supplied when creating the allocator semaphore. */
char malloc_sema_name[14] = {
#include "data_inc/D_01F27AB0.inc"
};

/* Name supplied when creating the exception semaphore. */
char exception_sema_name[16] = {
#include "data_inc/D_01F27AC0.inc"
};

char D_01F27AD0[136] = {
#include "data_inc/D_01F27AD0.inc"
};

u32 boot_exception_table[68] = {
#include "data_inc/D_01F27F80.inc"
};

u32 pal_boot_exception_table[68] = {
#include "data_inc/D_PAL_01F27F80.inc"
};
