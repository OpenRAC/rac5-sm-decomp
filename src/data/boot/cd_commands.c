/* Enables diagnostic output for disc commands. */
s32 SCE_CD_debug[1] = {0}; /* D_01EFC710 */

/* Gates signalling the callback thread and requesting its exit. */
s32 cd_callback_thread_present[1] = {0}; /* D_01EFC714 */

/* Semaphore signalled to wake the disc callback thread. */
s32 cd_callback_sema[1] = {
#include "data_inc/D_01EFC720.inc"
};

/* Suppresses the power off callback during disc library setup. */
s32 cd_poweroff_callback_blocked[1] = {0}; /* D_01EFC724 */

/* Semaphore released by the disc callback after a normal command. */
s32 _sceCd_ncmd_semid[1] = {
#include "data_inc/D_01EFC728.inc"
};

/* Semaphore polled before a special command. */
s32 _sceCd_scmd_semid[1] = {
#include "data_inc/D_01EFC72C.inc"
};

/* Semaphore polled before the disc ready request. */
s32 _sceCd_rcmd_semid[1] = {
#include "data_inc/D_01EFC730.inc"
};

/* Marks a pending callback while the read and sync paths wait. */
s32 _sceCd_c_cb_sem[1] = {0}; /* D_01EFC734 */

/* Flags tested when setting up a disc read. */
s32 _sceCd_ee_read_mode[1] = {0}; /* D_01EFC738 */

/* Set when installing the disc command handler and reset by disc initialization. */
s32 cd_command_handler_state[1] = {
#include "data_inc/D_01EFC748.inc"
};

/* Command number passed to the disc callback and cleared on return. */
s32 sceCdCbfunc_num[1] = {0}; /* D_01EFC760 */

/* Request buffer filled by the disc read routine. */
DiscReadStorage _sceCd_ncmdsdata[1] = {0}; /* D_01EFC800 */

/* Buffer passed to the read interrupt handler. */
u8 _sceCd_rd_intr_data[192] = {0}; /* D_01EFD800 */

/* Read position cleared and shared with the disc read service. */
s32 _sceCd_Read_cur_pos[1] = {0}; /* D_01EFD8C0 */

/* Remote call client for normal disc commands. */
DiscNormalClientStorage _sceCd_cd_ncmd[1] = {0}; /* D_01EFD8D0 */

/* Reply buffer shared by special disc commands. */
u32 _sceCd_scmdrdata[4] = {0}; /* D_01EFD900 */

/* Special command arguments for tray and media mode requests. */
s32 _sceCd_scmdsdata[272] = {0}; /* D_01EFDD40 */

/* Remote call client for special disc commands. */
DiscCommandClient _sceCd_cd_scmd[1] = {0}; /* D_01EFE280 */

/* Marks the start of a disc read request. */
char cd_read_start_message[17] = {
#include "data_inc/D_01F26550.inc"
};

/* Marks successful submission of a disc read. */
char cd_read_end_message[12] = {
#include "data_inc/D_01F26568.inc"
};
