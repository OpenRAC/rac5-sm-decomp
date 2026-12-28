/* Requires enough funds and an available offer before confirmation. */
u8 vendor_can_purchase[1] = {0}; /* D_L01_0020348C */

/* Checked against available funds and deducted on purchase. */
u32 vendor_purchase_cost[1] = {0}; /* D_L01_00203490 */

/* Adjusted by input and clamped to the purchase limit. */
s32 vendor_purchase_quantity[1] = {0}; /* D_L01_00203494 */

/* Set while filling the list and tested before purchase. */
u8 vendor_has_offers[1] = {0}; /* D_L01_00203498 */

/* Set when adding offers and tested when drawing the vendor menu. */
u8 D_L01_0020349A[1] = {0}; /* D_L01_0020349A */

/* Selects the input path and the displayed action label. */
u32 vendor_menu_state[1] = {0}; /* D_L01_002045A8 */

/* Detects changes to the selected vendor entry. */
u32 vendor_last_entry[1] = {0}; /* D_L01_002045B0 */

/* Formats a localized label and the calculated total. */
char vendor_total_format[6] = {
#include "data_inc/D_L01_00214460.inc"
};
