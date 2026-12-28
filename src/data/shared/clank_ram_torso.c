/* Two rows of movement parameters for the ram torso. */
RamTuning clank_ram_tuning[2] = {
#include "data_inc/D_L04_002447B8.inc"
};

/* Extension and retraction limits follow the leading control data. */
RamAnimation clank_ram_animation[1] = {
#include "data_inc/D_L04_00244810.inc"
};

/* Attachment test takes this table with the torso timer. */
u32 D_L04_00244820[4] = {
#include "data_inc/D_L04_00244820.inc"
};
