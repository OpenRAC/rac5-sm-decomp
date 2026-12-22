/* RAC5 role
 * Symbol: func_0284F0
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_027408.
 * Evidence: func_027408 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0284F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0284F0 */
extern int func_027408(int offset, unsigned char mask);

int func_0284F0(void)
{
    return func_027408(0x89, 0xff);
}
