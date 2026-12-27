/* RAC5 role
 * Symbol: func_1F4D08
 * Name: FadeTorsoRing
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: high
 * Behavior: Decreases the ring value by 1/25 when the mode flag is set and by about
 *   1/37 otherwise. Leaves negative results intact.
 * Evidence: ClankElectroTorsoUpdate passes its ring with the flag set. The two paths
 *   differ only in the amount subtracted.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1F61D0
 */
void func_1F4D08(float *a0, int a1)
{
    if (a1 != 0) {
        *a0 = *a0 - (1.0f / 25.0f);
    } else {
        *a0 = *a0 - 0.027027028f;
    }
}
