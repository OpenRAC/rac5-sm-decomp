/* RAC5 role
 * Symbol: func_0222F8
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_0213F8.
 * Evidence: func_0213F8 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0222F8, LEVEL_21.REL + 0x0222F8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0222F8 */
extern int func_0213F8(int offset, unsigned char mask);

int func_0222F8(void)
{
    return func_0213F8(0x89, 0xff);
}
