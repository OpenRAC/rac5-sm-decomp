/* Starts with the disc entry array pointer allocated when building the file system. */
DiscEntryStorage cdvdfs_storage[1] = {
#include "data_inc/D_01EFC6E8.inc"
};

/* Path component that returns the current disc entry. */
char cdvdfs_current_entry[2] = {
#include "data_inc/D_01F26310.inc"
};

/* Path component that selects the parent disc entry. */
char cdvdfs_parent_entry[3] = {
#include "data_inc/D_01F26318.inc"
};
