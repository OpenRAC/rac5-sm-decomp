/* RAC5 role
 * Symbol: func_01EBA290
 * Name: TransformFourBackward
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Transforms four complex samples, stored as eight values, in
 *   place. It differs from the forward version at 0x01EBA020 only in the sign
 *   with which the second and fourth result are combined.
 * Evidence: The backward complex transform calls this address when the block
 *   has eight values. The structure is that of the same routine in the public
 *   Ooura FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EBA290, one placement
 */

/* USA boot 0x01EBA290, 132 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EBA290(float *samples)
{
    float sum02_r, sum02_i, diff02_r, diff02_i;
    float sum13_r, sum13_i, diff13_r, diff13_i;

    sum02_r = samples[0] + samples[4];
    sum02_i = samples[1] + samples[5];
    diff02_r = samples[0] - samples[4];
    diff02_i = samples[1] - samples[5];
    sum13_r = samples[2] + samples[6];
    sum13_i = samples[3] + samples[7];
    diff13_r = samples[2] - samples[6];
    diff13_i = samples[3] - samples[7];
    samples[0] = sum02_r + sum13_r;
    samples[1] = sum02_i + sum13_i;
    samples[4] = sum02_r - sum13_r;
    samples[5] = sum02_i - sum13_i;
    samples[2] = diff02_r + diff13_i;
    samples[3] = diff02_i - diff13_r;
    samples[6] = diff02_r - diff13_i;
    samples[7] = diff02_i + diff13_r;
}
