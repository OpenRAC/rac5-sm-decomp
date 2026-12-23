/* RAC5 role
 * Symbol: func_186528
 * Name: CloseLaserTracerZoom
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Lets the zoom of the scope shrink by 1/6 per frame. The second
 *   argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it when the
 *   scope closes and passes the settings entry of the upgrade level. The field
 *   at 0x264 is the zoom step that the update adds.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x186528, LEVEL_02.REL + 0x19C4B8,
 *   LEVEL_03.REL + 0x186C38 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x186528 */
void func_186528(void *a0, void *tuning)
{
    void *v0 = *(void **)((char *)a0 + 0x58);
    *(float *)((char *)v0 + 0x264) = -0.16666667f;
}
