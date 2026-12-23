/* RAC5 role
 * Symbol: func_0F7B20
 * Name: StartNoSplash
 * Kind: descriptive
 * Subsystem: Player / Empty hooks
 * Confidence: high
 * Behavior: Starts nothing and returns 0. The point, the texture, the flags
 *   and the four floats are not read.
 * Evidence: The body is only the return of 0. LEVEL_20:0x037380 and
 *   LEVEL_20:0x037B90, which handle steps and water under the player, call it
 *   with a point, a texture, a size, a life and two angles. The lobby module
 *   leaves the splash out.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F7B20; 514 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F7B20 */
int func_0F7B20(void *first, void *second, int third, float fourth, float fifth, float sixth, float seventh)
{
    return 0;
}
