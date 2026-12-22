/* RAC5 role
 * Symbol: func_17EC90
 * Name: ExpireAfterDelay
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Shuts an object down with func_06F940 when the value at 0x70 is
 *   above 2.5.
 * Evidence: The value is an age that another function advances. func_06F940
 *   calls the release callback of the class and marks the object as ended.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17EC90; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x17EC90 */
extern void func_06F940(void *a0, int a1);
void func_17EC90(char *a0)
{
    if (*(float *)(a0 + 0x70) > 2.5f) {
        func_06F940(a0, 1);
    }
}
