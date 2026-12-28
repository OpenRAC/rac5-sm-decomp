/* Starts with the disc entry array pointer allocated when building the file system. */
AddressBlock40 cdvdfs[1] = {
#include "data_inc/D_01EFC6E8.inc"
};

/* Enables diagnostic output for disc commands. */
s32 SCE_CD_debug[1] = {0}; /* D_01EFC710 */

/* Gates signalling the callback thread and requesting its exit. */
s32 cd_callback_thread_present[1] = {0}; /* D_01EFC714 */

/* Previous command number printed when the special command channel is busy. */
s32 cd_last_scmd[1] = {0}; /* D_01EFC718 */

/* Previous command number printed when the normal command channel is busy. */
s32 cd_last_ncmd[1] = {0}; /* D_01EFC71C */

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

/* Controls whether the normal command client needs binding. */
s32 cd_ncmd_bind_state[1] = {
#include "data_inc/D_01EFC73C.inc"
};

/* Distinguishes the old and new disc ready paths. */
s32 _sceCd_old_module[1] = {
#include "data_inc/D_01EFC740.inc"
};

/* Marks the disc library as initialized. */
s32 _sceCd_CdInit_ON[1] = {0}; /* D_01EFC744 */

/* Set when installing the disc command handler and reset by disc initialization. */
s32 cd_command_handler_state[1] = {
#include "data_inc/D_01EFC748.inc"
};

/* Reset alongside the command handler state during disc initialization. */
s32 cd_init_reset_state[1] = {
#include "data_inc/D_01EFC74C.inc"
};

/* Controls binding of the disc ready client. */
s32 cd_ready_bind_state[1] = {
#include "data_inc/D_01EFC750.inc"
};

/* Controls binding of the special command client. */
s32 cd_scmd_bind_state[1] = {
#include "data_inc/D_01EFC754.inc"
};

/* Reset at startup and cleared on the initialization reply path. */
s32 cd_init_client_state[1] = {
#include "data_inc/D_01EFC758.inc"
};

/* Counter incremented by disc initialization and printed with the result. */
s32 cd_init_count[1] = {0}; /* D_01EFC75C */

/* Command number passed to the disc callback and cleared on return. */
s32 sceCdCbfunc_num[1] = {0}; /* D_01EFC760 */

/* Copy of the incoming disc callback number. */
s32 sceCdCbfunc_number[1] = {0}; /* D_01EFC764 */

/* Reply buffer for the normal disc ready command. */
s32 _sceCd_ncmdrdata[32] = {0}; /* D_01EFC780 */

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

/* Reply buffer for the disc ready service. */
s32 _sceCd_rcmdrdata[64] = {0}; /* D_01EFE180 */

/* Remote call client for special disc commands. */
DiscCommandClient _sceCd_cd_scmd[1] = {0}; /* D_01EFE280 */

/* Command number for the media mode request. */
s32 cd_mmode_command[1] = {
#include "data_inc/D_01EFE2A8.inc"
};

/* Size in bytes sent with the media mode command. */
s32 cd_mmode_send_size[1] = {
#include "data_inc/D_01EFE2AC.inc"
};

/* First entry gives the media mode reply size in bytes. */
s32 cd_mmode_reply_sizes[6] = {
#include "data_inc/D_01EFE2B0.inc"
};

/* Request semaphore identifiers indexed by file service queue slot. */
s32 _sceFs_q[32] = {
#include "data_inc/D_01EFEF58.inc"
};

/* Selects the uncached file service reply buffer. */
s32 fs_reply_buffer_index[1] = {0}; /* D_01EFEFD8 */

/* Checked before issuing file service requests. */
s32 fs_initialized[1] = {0}; /* D_01EFEFDC */

/* Selects the buffer index supplied by the file service reply. */
s32 fs_use_packet_buffer[1] = {0}; /* D_01EFEFE0 */

/* Semaphore acquired and released by the file service lock routines. */
s32 fs_lock_sema[1] = {
#include "data_inc/D_01EFEFE4.inc"
};

/* Protects file slot allocation and lookup. */
s32 fs_slot_sema[1] = {
#include "data_inc/D_01EFEFE8.inc"
};

/* Guards request queue updates during file operations. */
s32 fs_queue_sema[1] = {
#include "data_inc/D_01EFEFEC.inc"
};

/* Alternate signature pointer for file server version checks. */
u32 fs_alternate_signature[1] = {
#include "data_inc/D_01EFEFF0.inc"
};

/* Device used for file system initialization and construction. */
char app_filesystem_device[8] = {
#include "data_inc/D_01F1DFC8.inc"
};

/* Name supplied when initializing the configured device. */
char app_filesystem_name[12] = {
#include "data_inc/D_01F1DFD0.inc"
};

/* Path passed to the file system builder. */
char app_filesystem_path[2] = {
#include "data_inc/D_01F1DFE0.inc"
};

BootDispatchTable46 file_request_thread_switch_targets[1] = {
#include "data_inc/D_01F25FE0.inc"
};

/* Device passed to partition formatting and shutdown. */
char hdd_partition_device[5] = {
#include "data_inc/D_01F260A0.inc"
};

/* Device addressed when switching off the expansion bay. */
char hdd_expansion_device[7] = {
#include "data_inc/D_01F260A8.inc"
};

/* Option tag copied before the second numeric argument. */
char hdd_option_o[3] = {
#include "data_inc/D_01F260B0.inc"
};

/* Formats the numeric values of disk startup options. */
char hdd_option_format[3] = {
#include "data_inc/D_01F260B8.inc"
};

/* Option tag copied before the last numeric argument. */
char hdd_option_n[3] = {
#include "data_inc/D_01F260C0.inc"
};

/* First tag copied into the disk startup arguments. */
char hdd_option_m[3] = {
#include "data_inc/D_01F260C8.inc"
};

/* First hard disk prefix also used for device control. */
char hdd_first_prefix[6] = {
#include "data_inc/D_01F260D0.inc"
};

/* Second prefix accepted by the hard disk path test. */
char hdd_second_prefix[6] = {
#include "data_inc/D_01F260D8.inc"
};

/* Formats the partition file system prefix from the unit number. */
char hdd_unit_format[7] = {
#include "data_inc/D_01F260E0.inc"
};

/* Expansion module name checked at startup and shutdown. */
char hdd_expansion_module[5] = {
#include "data_inc/D_01F260E8.inc"
};

/* Separator appended before disk module filenames. */
char hdd_module_separator[2] = {
#include "data_inc/D_01F260F0.inc"
};

/* Expansion module filename appended to the module directory. */
char hdd_expansion_filename[9] = {
#include "data_inc/D_01F260F8.inc"
};

/* Name checked before loading the disk interface module. */
char hdd_ata_module[5] = {
#include "data_inc/D_01F26108.inc"
};

/* Disk interface module filename appended to the module directory. */
char hdd_ata_filename[9] = {
#include "data_inc/D_01F26110.inc"
};

/* Name checked before loading the hard disk driver. */
char hdd_driver_module[4] = {
#include "data_inc/D_01F26120.inc"
};

/* Hard disk driver filename appended to the module directory. */
char hdd_driver_filename[8] = {
#include "data_inc/D_01F26128.inc"
};

/* Partition file system module checked at startup and shutdown. */
char hdd_partition_module[4] = {
#include "data_inc/D_01F26130.inc"
};

/* Partition file system module filename appended to the module directory. */
char hdd_partition_filename[8] = {
#include "data_inc/D_01F26138.inc"
};

/* Separates fields in a partition path. */
char hdd_partition_separator[2] = {
#include "data_inc/D_01F26160.inc"
};

/* Version suffix appended to disc filenames. */
char disc_version_suffix[3] = {
#include "data_inc/D_01F26190.inc"
};

/* Prefix tested when identifying a disc path. */
char disc_device_prefix[8] = {
#include "data_inc/D_01F26198.inc"
};

/* Prefix tested when identifying a host path. */
char host_device_prefix[7] = {
#include "data_inc/D_01F262A0.inc"
};

/* Device name copied when measuring disk space. */
char hdd_space_device[6] = {
#include "data_inc/D_01F262A8.inc"
};

/* Partition suffix for the smallest supported size. */
char hdd_partition_suffix_128_mib[5] = {
#include "data_inc/D_01F262B0.inc"
};

/* Partition suffix for the second smallest supported size. */
char hdd_partition_suffix_256_mib[5] = {
#include "data_inc/D_01F262B8.inc"
};

/* Partition suffix for the third smallest supported size. */
char hdd_partition_suffix_512_mib[5] = {
#include "data_inc/D_01F262C0.inc"
};

/* Partition suffix for the fourth smallest supported size. */
char hdd_partition_suffix_1024_mib[3] = {
#include "data_inc/D_01F262C8.inc"
};

/* Partition suffix for the fifth smallest supported size. */
char hdd_partition_suffix_2048_mib[3] = {
#include "data_inc/D_01F262D0.inc"
};

/* Partition suffix for the sixth smallest supported size. */
char hdd_partition_suffix_4096_mib[3] = {
#include "data_inc/D_01F262D8.inc"
};

/* Partition suffix for the seventh smallest supported size. */
char hdd_partition_suffix_8192_mib[3] = {
#include "data_inc/D_01F262E0.inc"
};

/* Partition suffix for the eighth smallest supported size. */
char hdd_partition_suffix_16384_mib[4] = {
#include "data_inc/D_01F262E8.inc"
};

/* Partition suffix for the largest supported size. */
char hdd_partition_suffix_32768_mib[4] = {
#include "data_inc/D_01F262F0.inc"
};

/* File system type appended after the partition size. */
char hdd_partition_type_suffix[5] = {
#include "data_inc/D_01F262F8.inc"
};

/* Suffix removed from the end of a disc entry name. */
char cdvdfs_version_suffix[3] = {
#include "data_inc/D_01F26300.inc"
};

/* Path component that returns the current disc entry. */
char cdvdfs_current_entry[2] = {
#include "data_inc/D_01F26310.inc"
};

/* Path component that selects the parent disc entry. */
char cdvdfs_parent_entry[3] = {
#include "data_inc/D_01F26318.inc"
};

/* Name used when creating the normal command semaphore. */
char cd_ncmd_sema_name[14] = {
#include "data_inc/D_01F26360.inc"
};

/* Name used when creating the special command semaphore. */
char cd_scmd_sema_name[14] = {
#include "data_inc/D_01F26370.inc"
};

/* Name used when creating the disc ready semaphore. */
char cd_rcmd_sema_name[14] = {
#include "data_inc/D_01F26380.inc"
};

/* Name used when creating the callback semaphore. */
char cd_callback_sema_name[18] = {
#include "data_inc/D_01F26390.inc"
};

/* Reports the requested and previous normal commands. */
char cd_ncmd_busy_format[39] = {
#include "data_inc/D_01F26418.inc"
};

/* Reports a failure to bind the normal command service. */
char cd_ncmd_bind_error[24] = {
#include "data_inc/D_01F26440.inc"
};

/* Printed before waiting for normal command completion. */
char cd_sync_message[12] = {
#include "data_inc/D_01F26458.inc"
};

/* Printed before waiting for special command completion. */
char cd_sync_special_message[12] = {
#include "data_inc/D_01F26468.inc"
};

/* Reports the requested and previous special commands. */
char cd_scmd_busy_format[39] = {
#include "data_inc/D_01F26478.inc"
};

/* Reports a failure to bind the special command service. */
char cd_scmd_bind_error[24] = {
#include "data_inc/D_01F264A0.inc"
};

/* Reports the initialization result and count. */
char cd_init_result_format[32] = {
#include "data_inc/D_01F264B8.inc"
};

/* Printed before disc callback shutdown. */
char cd_shutdown_message[14] = {
#include "data_inc/D_01F264D8.inc"
};

/* Marks entry to the old disc ready path. */
char cd_old_ready_message[20] = {
#include "data_inc/D_01F264E8.inc"
};

/* Reports a disc ready service binding error. */
char cd_ready_bind_error[30] = {
#include "data_inc/D_01F26500.inc"
};

/* Marks completion of a disc ready check. */
char cd_ready_end_message[17] = {
#include "data_inc/D_01F26520.inc"
};

/* Marks entry to the disc ready check. */
char cd_ready_start_message[20] = {
#include "data_inc/D_01F26538.inc"
};

/* Marks the start of a disc read request. */
char cd_read_start_message[17] = {
#include "data_inc/D_01F26550.inc"
};

/* Marks successful submission of a disc read. */
char cd_read_end_message[12] = {
#include "data_inc/D_01F26568.inc"
};

/* Name used when creating the file slot semaphore. */
char fs_slot_sema_name[16] = {
#include "data_inc/D_01F277C0.inc"
};

/* Name used when creating the file request queue semaphore. */
char fs_queue_sema_name[16] = {
#include "data_inc/D_01F277D0.inc"
};

BootDispatchFileReply file_reply_switch_targets[1] = {
#include "data_inc/D_01F277E0.inc"
};

/* Semaphore name for the open request. */
char fs_open_sema_name[17] = {
#include "data_inc/D_01F27860.inc"
};

/* Semaphore name for the close request. */
char fs_close_sema_name[18] = {
#include "data_inc/D_01F27878.inc"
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

/* Semaphore name for the extended control request. */
char fs_ioctl_sema_name[19] = {
#include "data_inc/D_01F278F0.inc"
};

/* Semaphore name for the directory creation request. */
char fs_mkdir_sema_name[18] = {
#include "data_inc/D_01F27920.inc"
};

/* Semaphore name for the format request. */
char fs_format_sema_name[19] = {
#include "data_inc/D_01F27938.inc"
};

/* Semaphore name for the directory close request. */
char fs_close_directory_sema_name[19] = {
#include "data_inc/D_01F27968.inc"
};

/* Semaphore name for the directory read request. */
char fs_read_directory_sema_name[18] = {
#include "data_inc/D_01F27980.inc"
};

/* Semaphore name for the status query request. */
char fs_get_status_sema_name[20] = {
#include "data_inc/D_01F27998.inc"
};

/* Semaphore name for the status change request. */
char fs_change_status_sema_name[19] = {
#include "data_inc/D_01F279B0.inc"
};

/* Semaphore name for the rename request. */
char fs_rename_sema_name[19] = {
#include "data_inc/D_01F279C8.inc"
};

/* Semaphore name for the sync request. */
char fs_sync_sema_name[17] = {
#include "data_inc/D_01F279E0.inc"
};

/* Semaphore name for the mount request. */
char fs_mount_sema_name[18] = {
#include "data_inc/D_01F279F8.inc"
};

/* Semaphore name for the wide seek request. */
char fs_seek_wide_sema_name[20] = {
#include "data_inc/D_01F27A10.inc"
};

/* Semaphore name for the device control request. */
char fs_device_control_sema_name[19] = {
#include "data_inc/D_01F27A28.inc"
};
