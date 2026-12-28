/* Allocation label used for the corn animation resource. */
char corn_allocation_label[16] = {
#include "data_inc/D_L08_00278510.inc"
};

/* Scale field repeated at the stride of the transform records. */
u32 corn_transform_scale[107] = {
#include "data_inc/D_L08_00278554.inc"
};

/* Shared descriptor assigned while loading corn models. */
u32 corn_model_descriptor[10] = {
#include "data_inc/D_L08_00278700.inc"
};

/* Pool slots selected by the corn model setup loop. */
CornPoolSlot corn_pool_slots[2] = {
#include "data_inc/D_L08_00278728.inc"
};

/* Settings used to initialize the first corn pool. */
u32 corn_first_pool_settings[10] = {
#include "data_inc/D_L08_00278748.inc"
};

/* Settings used to initialize the second corn pool. */
u32 corn_second_pool_settings[10] = {
#include "data_inc/D_L08_00278770.inc"
};
