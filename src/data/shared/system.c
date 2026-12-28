/* Number of tracked synchronous file handles. */
u32 open_file_handle_count[1] = {0}; /* D_L01_001F4334 */

/* Number of tracked asynchronous file handles. */
u32 open_async_file_handle_count[1] = {0}; /* D_L01_001F4338 */

u32 D_L01_001F433C[1] = {0}; /* D_L01_001F433C */

u32 D_L01_001F4340[3] = {
#include "data_inc/D_L01_001F4340.inc"
};

s32 launch_integer_option_a[1] = {0}; /* D_L01_001F434C */

s32 launch_integer_option_b[1] = {0}; /* D_L01_001F4350 */

/* Frame timing checks this flag before wrapping the clock. */
u8 frame_timer_paused[1] = {0}; /* D_L01_001F4534 */

/* Set during level startup and tested by object loaders */
u8 level_startup_active[1] = {0}; /* D_L01_001F616C */

/* First float accumulates elapsed time for the edge blur */
BlurClock edge_blur_clock[1] = {
#include "data_inc/D_L01_001F6450.inc"
};

/* Display duration stored when a message is queued */
s32 help_slot_timer[2] = {0}; /* D_L01_001FC2D0 */

/* First word subtracted before allocating the heap buffer. */
s32 heap_size_reserve[2] = {
#include "data_inc/D_L01_00206D7C.inc"
};

/* Request slots searched for a free identifier and polled by state. */
FileRequestSlot file_request_pool[16] = {
#include "data_inc/D_L01_00206DB0.inc"
};

/* First word incremented when assigning a new request identifier. */
u32 file_request_generation[3] = {
#include "data_inc/D_L01_00206E70.inc"
};

/* Handle returned when opening the archive for reading. */
s32 wad_file_handle[1] = {0}; /* D_L01_00206E7C */

/* Argument compared when parsing the launch mode flag. */
char launch_mode_argument[3] = {
#include "data_inc/D_L01_0020BB38.inc"
};

/* Source name supplied to several allocation calls. */
char setup_allocation_file[18] = {
#include "data_inc/D_L01_0020BC28.inc"
};

/* Allocation label used for saved world state. */
char instance_backup_alloc_file[15] = {
#include "data_inc/D_L01_0020BE18.inc"
};

/* Directory supplied before the path tail. */
char path_project_directory[32] = {
#include "data_inc/D_L01_0020CE20.inc"
};

/* Allocation site for model instance data and parts. */
char model_instance_alloc_file[30] = {
#include "data_inc/D_L01_0020DCA0.inc"
};

/* Compared with the level geometry header. */
char bog_header_magic[5] = {
#include "data_inc/D_L01_002175F8.inc"
};

u8 D_L01_002175FD[3] = {0}; /* D_L01_002175FD */

/* Allocation site for the level geometry record. */
char bog_level_alloc_file[23] = {
#include "data_inc/D_L01_00217600.inc"
};

/* The file opener tests this prefix when selecting the read update mode. */
char hit_fopen_read_update_mode[3] = {
#include "data_inc/D_L01_00217D68.inc"
};

u8 D_L01_00217D6B[5] = {0}; /* D_L01_00217D6B */

/* The file opener tests this prefix when selecting the write update mode. */
char hit_fopen_write_update_mode[3] = {
#include "data_inc/D_L01_00217D70.inc"
};

u8 D_L01_00217D73[5] = {0}; /* D_L01_00217D73 */

/* The file opener tests this prefix when selecting the append update mode. */
char hit_fopen_append_update_mode[3] = {
#include "data_inc/D_L01_00217D78.inc"
};

u8 D_L01_00217D7B[5] = {0}; /* D_L01_00217D7B */

/* The file opener tests this prefix when selecting the read mode. */
char hit_fopen_read_mode[2] = {
#include "data_inc/D_L01_00217D80.inc"
};

u16 D_L01_00217D82[3] = {0}; /* D_L01_00217D82 */

/* The file opener tests this prefix when selecting the write mode. */
char hit_fopen_write_mode[2] = {
#include "data_inc/D_L01_00217D88.inc"
};

u16 D_L01_00217D8A[3] = {0}; /* D_L01_00217D8A */

/* The file opener tests this prefix when selecting the append mode. */
char hit_fopen_append_mode[2] = {
#include "data_inc/D_L01_00217D90.inc"
};

u16 D_L01_00217D92[3] = {0}; /* D_L01_00217D92 */

u16 D_L01_00217D98[] = {
#include "data_inc/D_L01_00217D98.inc"
};

/* Allocation site for the first flying car slot table. */
char flying_car_first_alloc_file[74] = {
#include "data_inc/D_L01_00221448.inc"
};

/* Allocation site for the second flying car slot table. */
char flying_car_second_alloc_file[62] = {
#include "data_inc/D_L01_00221708.inc"
};

/* Allocation site for the third flying car slot table. */
char flying_car_third_alloc_file[64] = {
#include "data_inc/D_L01_002219C0.inc"
};
