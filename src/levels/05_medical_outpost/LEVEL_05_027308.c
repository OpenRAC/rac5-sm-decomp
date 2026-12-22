/* RAC5 role
 * Symbol: func_027308
 * Name: GetShopCurrency
 * Kind: inferred
 * Subsystem: Save data / Counters
 * Confidence: low
 * Behavior: Returns the whole byte 0x89 of the flag table through
 *   func_026148.
 * Evidence: func_026148 returns the selected bits of one byte of the table,
 *   here with the mask 0xFF. The shop page compares the result with the price
 *   of an entry and prints it, so the byte holds an amount that the player can
 *   spend. Which currency it is has not been established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x027308; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x027308 */
extern int func_026148(int offset, unsigned char mask);

int func_027308(void)
{
    return func_026148(0x89, 0xff);
}
