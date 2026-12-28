/* Reads a signed configuration value. */
char config_signed_format[3] = {
#include "data_inc/D_L01_00217710.inc"
};

/* Reads an unsigned configuration value. */
char config_unsigned_format[3] = {
#include "data_inc/D_L01_00217718.inc"
};

/* Reads a floating point configuration value. */
char config_float_format[3] = {
#include "data_inc/D_L01_00217720.inc"
};

/* The configuration reader accepts this spelling for true regardless of case. */
char config_true_token[8] = {
#include "data_inc/D_L01_00217728.inc"
};

/* The full word comparison selects true only after the initial letter checks. */
char config_on_token[3] = {
#include "data_inc/D_L01_00217730.inc"
};

/* The configuration reader accepts this spelling for true regardless of case. */
char config_yes_token[4] = {
#include "data_inc/D_L01_00217738.inc"
};

/* The configuration reader accepts this spelling for false regardless of case. */
char config_false_token[8] = {
#include "data_inc/D_L01_00217740.inc"
};

/* The configuration reader accepts this spelling for false regardless of case. */
char config_off_token[4] = {
#include "data_inc/D_L01_00217748.inc"
};

/* The configuration reader accepts this spelling for false regardless of case. */
char config_no_token[3] = {
#include "data_inc/D_L01_00217750.inc"
};

/* Source file passed to the configuration allocator. */
char config_alloc_source[25] = {
#include "data_inc/D_L01_00217758.inc"
};
