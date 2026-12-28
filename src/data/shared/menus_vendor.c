/* Gates insertion of qualifying offers into the list. */
u8 vendor_include_optional_offers[1] = {
#include "data_inc/D_L01_0020349B.inc"
};

/* Buffer passed to list setup before adding offers. */
u8 vendor_list_storage[4096] = {0}; /* D_L01_002035A8 */
