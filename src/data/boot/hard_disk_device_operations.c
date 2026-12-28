/* Device passed to partition formatting and shutdown. */
char hdd_partition_device[5] = {
#include "data_inc/D_01F260A0.inc"
};

/* Device addressed when switching off the expansion bay. */
char hdd_expansion_device[7] = {
#include "data_inc/D_01F260A8.inc"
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
