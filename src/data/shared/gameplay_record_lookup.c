/* Skips preview key selection when the object key matches. */
u32 vendor_excluded_key[1] = {0}; /* D_L01_002034A0 */

/* First record key checked before drawing the model. */
s32 preview_primary_key[1] = {0}; /* D_L01_002045B4 */

/* Second record key checked before drawing the model. */
s32 preview_secondary_key[1] = {0}; /* D_L01_002045B8 */

/* Selects a different drawing path for the alternate key lookup. */
u8 D_L01_002045BC[1] = {0}; /* D_L01_002045BC */

/* Converted to a key during target record selection. */
char target_record_key_name[12] = {
#include "data_inc/D_L01_00214468.inc"
};
