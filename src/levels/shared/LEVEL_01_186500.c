/* RAC5 role
 * Symbol: func_186500
 * Name: OpenLaserTracerScope
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Starts the opening of the scope: sets the state to 1 and a
 *   second byte to 0x0B and lets the zoom grow by 1/15 per frame. The second
 *   argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it when fire
 *   is held in the idle state and passes the settings entry of the upgrade
 *   level. The field at 0x264 is the zoom step that this function adds.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x186500, LEVEL_02.REL + 0x19C490,
 *   LEVEL_03.REL + 0x186C10 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x186500 */
void func_186500(void *a0, void *tuning)
{
    void *a1 = *(void **)((char *)a0 + 0x58);
    *(char *)((char *)a0 + 0x46) = 1;
    *(char *)((char *)a0 + 0x45) = 0x0B;
    *(float *)((char *)a1 + 0x264) = 0.06666667f;
}
