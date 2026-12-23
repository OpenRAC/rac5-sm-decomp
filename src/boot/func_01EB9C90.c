/* RAC5 role
 * Symbol: func_01EB9C90
 * Name: RealSpectrumToComplex
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Turns the coefficients of a real transform into the input of the
 *   backward complex transform, in place. Each mirrored pair of complex values
 *   is corrected by one common change computed from two table entries, with
 *   the opposite rotation of the routine at 0x01EB9BC0.
 * Evidence: Rdft and ddct call this address before the backward complex
 *   transform with the cosine table. The structure is that of the same routine
 *   in the public Ooura FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EB9C90, one placement
 */

/* USA boot 0x01EB9C90, 208 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EB9C90(int count, float *samples, int table_size, const float *cosines)
{
    int half;
    int step;
    int column;
    int low;
    int high;
    float weight_r, weight_i;
    float value_r, value_i;
    float change_r, change_i;

    half = count >> 1;
    step = 2 * table_size / half;
    column = 0;
    for (low = 2; low < half; low += 2) {
        high = count - low;
        column += step;
        weight_r = 0.5f - cosines[table_size - column];
        weight_i = cosines[column];
        value_r = samples[low] - samples[high];
        value_i = samples[low + 1] + samples[high + 1];
        change_r = weight_r * value_r + weight_i * value_i;
        change_i = weight_r * value_i - weight_i * value_r;
        samples[low] -= change_r;
        samples[low + 1] -= change_i;
        samples[high] += change_r;
        samples[high + 1] -= change_i;
    }
}
