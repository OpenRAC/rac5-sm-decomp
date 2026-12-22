/* RAC5 role
 * Symbol: func_0274F8
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_026410.
 * Evidence: func_026410 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0274F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0274F8 */
extern int func_026410(int offset, unsigned char mask);

int func_0274F8(void)
{
    return func_026410(0x89, 0xff);
}
