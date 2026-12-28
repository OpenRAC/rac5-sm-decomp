/* Maps the selected slot to an archive entry. */
u8 planet_screen_entry_by_slot[16] = {
#include "data_inc/D_L01_001FEF98.inc"
};

/* Positions and picture indices shared by loading and drawing. */
LevelSelectSlot level_select_slots[10] = {
#include "data_inc/D_L01_001FEFA8.inc"
};

/* Used to read the archive and poll its status. */
u32 planet_screen_file_handle[1] = {
#include "data_inc/D_L01_001FEFFC.inc"
};

/* Opened at the start of planet picture loading. */
char planet_screen_pack_path[23] = {
#include "data_inc/D_L01_00212C48.inc"
};

/* Opened after the planet pictures to load the selected banner. */
char planet_banner_pack_path[23] = {
#include "data_inc/D_L01_00212C60.inc"
};
