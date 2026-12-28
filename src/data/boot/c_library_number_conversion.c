/* Double precision infinity used during string conversion. */
u32 sn___infinity[2] = {
#include "data_inc/D_01F27360.inc"
};

/* Decimal powers used to scale the parsed mantissa. */
u32 __mprec_tens[50] = {
#include "data_inc/D_01F273C0.inc"
};

/* Large positive powers used for decimal exponent scaling. */
u32 __mprec_bigtens[10] = {
#include "data_inc/D_01F27488.inc"
};

/* Small powers used for negative decimal exponents. */
u32 __mprec_tinytens[10] = {
#include "data_inc/D_01F274B0.inc"
};
