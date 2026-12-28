/* Flying car setup saves the model count here. */
u32 D_L01_002079B0[3] = {
#include "data_inc/D_L01_002079B0.inc"
};

/* Flying car setup stores the count in the first word. */
u32 D_L01_002079C0[3] = {
#include "data_inc/D_L01_002079C0.inc"
};

/* Flying car code uses the first word as a count. */
u32 D_L01_002079D0[] = {
#include "data_inc/D_L01_002079D0.inc"
};

/* Allocation site for the first flying car slot table. */
char flying_car_first_alloc_file[74] = {
#include "data_inc/D_L01_00221448.inc"
};

/* Stored in the link of each record in the first flying car table. */
u32 D_L01_002215E0[40] = {
#include "data_inc/D_L01_002215E0.inc"
};

/* Allocation site for the second flying car slot table. */
char flying_car_second_alloc_file[62] = {
#include "data_inc/D_L01_00221708.inc"
};

/* Stored in the link of each record in the second flying car table. */
u32 D_L01_00221898[40] = {
#include "data_inc/D_L01_00221898.inc"
};

/* Allocation site for the third flying car slot table. */
char flying_car_third_alloc_file[64] = {
#include "data_inc/D_L01_002219C0.inc"
};

/* Stored in the link of each record in the third flying car table. */
u32 D_L01_00221B38[40] = {
#include "data_inc/D_L01_00221B38.inc"
};
