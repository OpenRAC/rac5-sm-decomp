/* RAC5 role
 * Symbol: func_025C78
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_024D38.
 * Evidence: func_024D38 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x025C78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x025C78 */
extern int func_024D38(int offset, unsigned char mask);

int func_025C78(void)
{
    return func_024D38(0x89, 0xff);
}
