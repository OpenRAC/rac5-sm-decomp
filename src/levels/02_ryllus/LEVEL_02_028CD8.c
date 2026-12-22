/* RAC5 role
 * Symbol: func_028CD8
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_027BF0.
 * Evidence: func_027BF0 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x028CD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x028CD8 */
extern int func_027BF0(int offset, unsigned char mask);

int func_028CD8(void)
{
    return func_027BF0(0x89, 0xff);
}
