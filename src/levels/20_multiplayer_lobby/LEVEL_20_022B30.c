/* RAC5 role
 * Symbol: func_022B30
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_021A20.
 * Evidence: func_021A20 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x022B30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x022B30 */
extern int func_021A20(int offset, unsigned char mask);

int func_022B30(void)
{
    return func_021A20(0x89, 0xff);
}
