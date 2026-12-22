/* RAC5 role
 * Symbol: func_022CD8
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_021D98.
 * Evidence: func_021D98 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x022CD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x022CD8 */
extern int func_021D98(int offset, unsigned char mask);

int func_022CD8(void)
{
    return func_021D98(0x89, 0xff);
}
