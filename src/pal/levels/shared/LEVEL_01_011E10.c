/* RAC5 role
 * Symbol: func_011E10
 * Name: InitShakeSource
 * Kind: descriptive
 * Subsystem: Camera / Shake
 * Confidence: high
 * Behavior: Set the position, inner and outer radii and amplitude limits of a camera
 *   shake. Start at full strength and subtract 1/25 divided by the duration each frame.
 * Evidence: AddExplosionShake calls this initializer. The nine floats match the records
 *   in UpdateCameraShake, which uses the radii for falloff and removes spent sources.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x011E68
 */
void func_011E10(float *a0, float *a1, float f12, float f13, float f14,
                 float f15, float f16)
{
    a0[0] = a1[0];
    a0[1] = a1[1];
    a0[2] = a1[2];
    a0[3] = f12;
    a0[4] = f13;
    a0[5] = f14;
    a0[6] = f15;
    a0[7] = 1.0f;
    a0[8] = (-(1.0f / 25.0f)) / f16;
}
