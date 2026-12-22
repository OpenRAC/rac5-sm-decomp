/* RAC5 role
 * Symbol: func_028850
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_027768.
 * Evidence: func_027768 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x028850; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x028850 */
extern int func_027768(int offset, unsigned char mask);

int func_028850(void)
{
    return func_027768(0x89, 0xff);
}
