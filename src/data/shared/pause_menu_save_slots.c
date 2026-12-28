/* Selects the title and drawing path for the save page. */
s32 save_slot_page_mode[1] = {0}; /* D_L01_00200BA0 */

/* Formats the label with hours and minutes. */
char save_time_format[12] = {
#include "data_inc/D_L01_002132D8.inc"
};

/* Formats a labelled date with three fields. */
char save_date_format[17] = {
#include "data_inc/D_L01_002132E8.inc"
};

/* Copies a localized label into the save line. */
char save_label_format[3] = {
#include "data_inc/D_L01_00213300.inc"
};

/* Inserts a space in the save details. */
char save_detail_space[2] = {
#include "data_inc/D_L01_00213308.inc"
};

/* Formats a label and challenge count. */
char save_challenge_format[6] = {
#include "data_inc/D_L01_00213310.inc"
};

/* Formats the bolt count before its label. */
char save_bolts_format[5] = {
#include "data_inc/D_L01_00213318.inc"
};
