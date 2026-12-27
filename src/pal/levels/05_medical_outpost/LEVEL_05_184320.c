/* RAC5 role
 * Symbol: func_184320
 * Name: AdvanceBossPulse
 * Kind: descriptive
 * Subsystem: Boss / Bomb
 * Confidence: medium
 * Behavior: Raises or lowers the pulse by 0.36 and reverses direction on reaching or
 *   crossing either zero or one.
 * Evidence: UpdateBossBombCloud and the mini-boss update both use this routine. The
 *   direction byte flips without clamping the value.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x185778
 */
void func_184320(char *a0)
{
    float f;

    if (*(unsigned char *)(a0 + 0x44)) {
        f = *(float *)(a0 + 0x40) + 0.36f;
        *(float *)(a0 + 0x40) = f;
        if (f >= 1.0f)
            *(unsigned char *)(a0 + 0x44) = 0;
    } else {
        f = *(float *)(a0 + 0x40) - 0.36f;
        *(float *)(a0 + 0x40) = f;
        if (f <= 0.0f)
            *(unsigned char *)(a0 + 0x44) = 1;
    }
}
