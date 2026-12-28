/* Separates module path components and identifies the top card directory. */
char card_path_separator[2] = {
#include "data_inc/D_01F261B8.inc"
};

/* Name checked before loading the serial interface manager. */
char card_serial_module[8] = {
#include "data_inc/D_01F261E0.inc"
};

/* Serial interface manager filename appended to the module directory. */
char card_serial_filename[12] = {
#include "data_inc/D_01F261E8.inc"
};

/* Module name used to find the card manager. */
char card_manager_module[6] = {
#include "data_inc/D_01F261F8.inc"
};

/* Card manager filename appended to the module directory. */
char card_manager_filename[10] = {
#include "data_inc/D_01F26200.inc"
};

/* Module name used to find the card server. */
char card_server_module[7] = {
#include "data_inc/D_01F26210.inc"
};

/* Card server filename appended to the module directory. */
char card_server_filename[11] = {
#include "data_inc/D_01F26218.inc"
};

/* Search wildcard appended to the top card directory. */
char card_top_wildcard[2] = {
#include "data_inc/D_01F26228.inc"
};

/* Search suffix appended to a nested card directory. */
char card_subdir_wildcard[3] = {
#include "data_inc/D_01F26230.inc"
};

/* First device prefix accepted by the memory card path test. */
char card_first_prefix[6] = {
#include "data_inc/D_01F26278.inc"
};

/* Second device prefix accepted by the memory card path test. */
char card_second_prefix[6] = {
#include "data_inc/D_01F26280.inc"
};
