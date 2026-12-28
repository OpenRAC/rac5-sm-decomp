/* Request semaphore identifiers indexed by file service queue slot. */
s32 _sceFs_q[32] = {
#include "data_inc/D_01EFEF58.inc"
};

/* Checked before issuing file service requests. */
s32 fs_initialized[1] = {0}; /* D_01EFEFDC */

/* Guards request queue updates during file operations. */
s32 fs_queue_sema[1] = {
#include "data_inc/D_01EFEFEC.inc"
};

/* Semaphore name for the seek request. */
char fs_seek_sema_name[18] = {
#include "data_inc/D_01F27890.inc"
};

/* Semaphore name for the read request. */
char fs_read_sema_name[17] = {
#include "data_inc/D_01F278A8.inc"
};

/* Semaphore name for the write request. */
char fs_write_sema_name[18] = {
#include "data_inc/D_01F278C0.inc"
};

/* Semaphore name for the format request. */
char fs_format_sema_name[19] = {
#include "data_inc/D_01F27938.inc"
};

/* Semaphore name for the status change request. */
char fs_change_status_sema_name[19] = {
#include "data_inc/D_01F279B0.inc"
};

/* Semaphore name for the rename request. */
char fs_rename_sema_name[19] = {
#include "data_inc/D_01F279C8.inc"
};

/* Semaphore name for the mount request. */
char fs_mount_sema_name[18] = {
#include "data_inc/D_01F279F8.inc"
};

/* Semaphore name for the wide seek request. */
char fs_seek_wide_sema_name[20] = {
#include "data_inc/D_01F27A10.inc"
};
