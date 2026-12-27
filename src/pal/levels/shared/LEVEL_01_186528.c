/* RAC5 role
 * Symbol: func_186528
 * Name: CloseLaserTracerZoom
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Lets the zoom of the scope shrink by 1/5 per frame. The second
 *   argument is not read.
 * Evidence: LEVEL_01:0x182F90, the update of the scope, calls it when the
 *   scope closes and passes the settings entry of the upgrade level. The field
 *   at 0x264 is the zoom step that the update adds.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x187968
 */

/* LEVEL_01.REL:0x187968 */
void func_186528(void *a0, void *tuning)
{
    void *v0 = *(void **)((char *)a0 + 0x58);
    *(float *)((char *)v0 + 0x264) = -0.2f;
}
