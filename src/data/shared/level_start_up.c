/* Startup stores the handle for the first lookup or an invalid sentinel. */
u32 level_primary_handle[1] = {
#include "data_inc/D_L01_001EF2A4.inc"
};

/* Startup enables all bits and the slot loop tests one bit per slot. */
u32 level_slot_mask[1] = {
#include "data_inc/D_L01_001EF2A8.inc"
};

/* Startup counts the resolved slots and the slot loop reads this bound. */
u8 level_slot_count[1] = {0}; /* D_L01_001EF2AC */

/* Startup saves the low bits of the second header word. */
u32 level_header_low_bits[1] = {0}; /* D_L01_001EF3D0 */

/* Points past the first two words of the loaded block. */
u32 level_payload_start[1] = {0}; /* D_L01_001EF3D4 */

/* Set during level startup and tested by object loaders */
u8 level_startup_active[1] = {0}; /* D_L01_001F616C */

/* First word supplies the context for asset lookup by signature. */
u32 wad_asset_context[] = {
#include "data_inc/D_L01_00206E8C.inc"
};

/* Selects level budgets and branches during setup. */
s32 level_setting[1] = {
#include "data_inc/D_L01_0021A7F0.inc"
};

/* Name used when starting the level modules. */
char D_L16_001D04D8[] = {
#include "data_inc/D_L16_001D04D8.inc"
};
