/* RAC5 role
 * Symbol: func_17F2C8
 * Name: ExpireAfterDelay
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Shuts an object down with func_06F008 when the value at 0x70 is
 *   above 2.5.
 * Evidence: The value is an age that another function advances. func_06F008
 *   calls the release callback of the class and marks the object as ended.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x17F2C8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x17F2C8 */
void func_06F008(int a0, int a1);

void func_17F2C8(int a0)
{
    if (*(float *)(a0 + 0x70) > 2.5f) {
        func_06F008(a0, 1);
    }
}
