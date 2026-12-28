/* Player state word saved on pause */
s32 D_L01_001FCA08[1] = {0}; /* D_L01_001FCA08 */

/* Gadget identifiers indexed by row and column. */
WeaponGridRow weapon_grid_items[3] = {
#include "data_inc/D_L01_00204968.inc"
};

/* Column used to position the slot cursor. */
s32 weapon_grid_slot_column[1] = {0}; /* D_L01_002049AC */

/* Row used to position the slot cursor. */
s32 weapon_grid_slot_row[1] = {0}; /* D_L01_002049B0 */

/* Compared with the selected grid value and cleared on reset. */
u32 D_L01_002049B4[1] = {0}; /* D_L01_002049B4 */

/* Input toggles which group of widgets is displayed. */
u8 weapon_grid_mode[1] = {0}; /* D_L01_002049B8 */
