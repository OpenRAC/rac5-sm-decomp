/* Saves the type callback for later restoration. */
u32 challax_saved_callback[1] = {0}; /* D_L06_001F7750 */

/* State changes set or clear the owner pointer at the start. */
u32 challax_callback_owner[8] = {
#include "data_inc/D_L06_001F7754.inc"
};
