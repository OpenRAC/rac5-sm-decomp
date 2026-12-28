/* Address advanced as each global destructor is called. */
u32 global_destructor_cursor[1] = {
#include "data_inc/D_L01_00209950.inc"
};

/* Constructor addresses called in reverse order after reading the count. */
u32 global_constructor_list[] = {
#include "data_inc/D_L01_0020ACF0.inc"
};
