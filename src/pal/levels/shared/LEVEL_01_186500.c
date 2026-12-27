/* RAC5 role
 * Symbol: func_186500
 * Name: OpenLaserTracerScope
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Starts the opening of the scope: sets the state to 1 and a
 *   second byte to 0x0B and lets the zoom grow by 2/25 per frame. The second
 *   argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it when fire
 *   is held in the idle state and passes the settings entry of the upgrade
 *   level. The field at 0x264 is the zoom step that this function adds.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x187940
 */

/* LEVEL_01.REL:0x187940 */
void func_186500(void *a0, void *tuning)
{
    void *a1 = *(void **)((char *)a0 + 0x58);
    *(char *)((char *)a0 + 0x46) = 1;
    *(char *)((char *)a0 + 0x45) = 0x0B;
    *(float *)((char *)a1 + 0x264) = 2.0f / 25;
}
