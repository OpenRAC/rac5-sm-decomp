/* RAC5 role
 * Symbol: func_1F4930
 * Name: FadeTorsoGlow
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: high
 * Behavior: Reduces one glow value by the stored rate and another by one sixth on each
 *   update. Neither value is clamped.
 * Evidence: ClankElectroTorsoUpdate passes its glow record immediately after stepping
 *   the ring. The ram and saw torso updates use the same pair.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1F5DF8
 */
void func_1F4930(void *a0)
{
    float f1 = *(float *)((char *)a0 + 0x0C) - *(float *)((char *)a0 + 0x24);
    float f0 = *(float *)((char *)a0 + 0x10) - 0.16666667f;
    *(float *)((char *)a0 + 0x10) = f0;
    *(float *)((char *)a0 + 0x0C) = f1;
}
