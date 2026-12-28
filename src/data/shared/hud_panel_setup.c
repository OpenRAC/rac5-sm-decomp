/* Holds the address of the loaded picture before conversion. */
u32 planet_screen_image_address[1] = {0}; /* D_L01_001FEF74 */

/* Supplies the selected archive entry size to the image loader. */
u32 planet_screen_image_size[1] = {0}; /* D_L01_001FEF78 */

/* Receives the image drawn behind the level selection. */
u32 planet_screen_image[1] = {0}; /* D_L01_001FEF7C */

/* Index used for the current archive request. */
s32 planet_screen_loading_slot[1] = {
#include "data_inc/D_L01_001FEF80.inc"
};

/* Points to the archive used for individual picture requests. */
u32 planet_screen_picture_pak[1] = {0}; /* D_L01_001FEF88 */

/* Limits the archive header and selected picture together. */
u32 planet_screen_picture_capacity[1] = {0}; /* D_L01_001FEF8C */

/* Base address added to the initial archive offsets. */
u32 planet_screen_base_pak[1] = {0}; /* D_L01_001FEF90 */

/* Receives the part of the archive read separately. */
u32 planet_screen_split_buffer[1] = {0}; /* D_L01_001FEF94 */

/* Selects the next step of the asynchronous loader. */
s32 planet_screen_load_state[1] = {0}; /* D_L01_001FEFF8 */
