/* RAC5 role
 * Symbol: func_01EBA3E8
 * Name: ApplyCosineWeights
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Applies the cosine weights of the discrete cosine transform to
 *   the samples in place. For each pair that is mirrored around the middle it
 *   combines the two samples with the difference and the sum of two table
 *   entries; the middle sample is scaled by the first entry.
 * Evidence: Ddct calls this address in both directions with the cosine table
 *   that follows the weight table. The structure is that of the same routine
 *   in the public Ooura FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EBA3E8, one placement
 */

/* USA boot 0x01EBA3E8, 172 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EBA3E8(int count, float *samples, int table_size, const float *cosines)
{
    int half;
    int step;
    int column;
    int low;
    int high;
    float weight_r, weight_i;
    float turned;

    half = count >> 1;
    step = table_size / count;
    column = 0;
    for (low = 1; low < half; low++) {
        high = count - low;
        column += step;
        weight_r = cosines[column] - cosines[table_size - column];
        weight_i = cosines[column] + cosines[table_size - column];
        turned = weight_i * samples[low] - weight_r * samples[high];
        samples[low] = weight_r * samples[low] + weight_i * samples[high];
        samples[high] = turned;
    }
    samples[half] *= cosines[0];
}
