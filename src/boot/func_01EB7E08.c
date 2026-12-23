/* RAC5 role
 * Symbol: func_01EB7E08
 * Name: SplitRadixPass
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs one pass of the transform over a block of complex samples
 *   in place. It combines four samples that lie a quarter of the block apart,
 *   moving from both ends of the quarter to its middle, and rotates the third
 *   and fourth result with two pairs of weights from the table.
 * Evidence: The first, the middle and the mirrored samples have their own
 *   code, and the middle ones use only the weight at index 1. The structure is
 *   that of the same routine in the public Ooura FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EB7E08, one placement
 */

/* USA boot 0x01EB7E08, 896 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EB7E08(int count, float *samples, const float *weights)
{
    int low, high1, high2, high3;
    int at, half, step, column;
    float diagonal, w1_r, w1_i, w3_r, w3_i;
    float a_r, a_i, b_r, b_i, c_r, c_i, d_r, d_i;

    half = count >> 3;
    step = 2 * half;
    high1 = step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[0] + samples[high2];
    a_i = samples[1] + samples[high2 + 1];
    b_r = samples[0] - samples[high2];
    b_i = samples[1] - samples[high2 + 1];
    c_r = samples[high1] + samples[high3];
    c_i = samples[high1 + 1] + samples[high3 + 1];
    d_r = samples[high1] - samples[high3];
    d_i = samples[high1 + 1] - samples[high3 + 1];
    samples[0] = a_r + c_r;
    samples[1] = a_i + c_i;
    samples[high1] = a_r - c_r;
    samples[high1 + 1] = a_i - c_i;
    samples[high2] = b_r - d_i;
    samples[high2 + 1] = b_i + d_r;
    samples[high3] = b_r + d_i;
    samples[high3 + 1] = b_i - d_r;

    diagonal = weights[1];
    column = 0;
    for (at = 2; at < half; at += 2) {
        column += 4;
        w1_r = weights[column];
        w1_i = weights[column + 1];
        w3_r = weights[column + 2];
        w3_i = -weights[column + 3];

        high1 = at + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[at] + samples[high2];
        a_i = samples[at + 1] + samples[high2 + 1];
        b_r = samples[at] - samples[high2];
        b_i = samples[at + 1] - samples[high2 + 1];
        c_r = samples[high1] + samples[high3];
        c_i = samples[high1 + 1] + samples[high3 + 1];
        d_r = samples[high1] - samples[high3];
        d_i = samples[high1 + 1] - samples[high3 + 1];
        samples[at] = a_r + c_r;
        samples[at + 1] = a_i + c_i;
        samples[high1] = a_r - c_r;
        samples[high1 + 1] = a_i - c_i;
        a_r = b_r - d_i;
        a_i = b_i + d_r;
        samples[high2] = w1_r * a_r - w1_i * a_i;
        samples[high2 + 1] = w1_r * a_i + w1_i * a_r;
        a_r = b_r + d_i;
        a_i = b_i - d_r;
        samples[high3] = w3_r * a_r + w3_i * a_i;
        samples[high3 + 1] = w3_r * a_i - w3_i * a_r;

        low = step - at;
        high1 = low + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[low] + samples[high2];
        a_i = samples[low + 1] + samples[high2 + 1];
        b_r = samples[low] - samples[high2];
        b_i = samples[low + 1] - samples[high2 + 1];
        c_r = samples[high1] + samples[high3];
        c_i = samples[high1 + 1] + samples[high3 + 1];
        d_r = samples[high1] - samples[high3];
        d_i = samples[high1 + 1] - samples[high3 + 1];
        samples[low] = a_r + c_r;
        samples[low + 1] = a_i + c_i;
        samples[high1] = a_r - c_r;
        samples[high1 + 1] = a_i - c_i;
        a_r = b_r - d_i;
        a_i = b_i + d_r;
        samples[high2] = w1_i * a_r - w1_r * a_i;
        samples[high2 + 1] = w1_i * a_i + w1_r * a_r;
        a_r = b_r + d_i;
        a_i = b_i - d_r;
        samples[high3] = w3_i * a_r + w3_r * a_i;
        samples[high3 + 1] = w3_i * a_i - w3_r * a_r;
    }

    low = half;
    high1 = low + step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[low] + samples[high2];
    a_i = samples[low + 1] + samples[high2 + 1];
    b_r = samples[low] - samples[high2];
    b_i = samples[low + 1] - samples[high2 + 1];
    c_r = samples[high1] + samples[high3];
    c_i = samples[high1 + 1] + samples[high3 + 1];
    d_r = samples[high1] - samples[high3];
    d_i = samples[high1 + 1] - samples[high3 + 1];
    samples[low] = a_r + c_r;
    samples[low + 1] = a_i + c_i;
    samples[high1] = a_r - c_r;
    samples[high1 + 1] = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    samples[high2] = diagonal * (a_r - a_i);
    samples[high2 + 1] = diagonal * (a_i + a_r);
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    samples[high3] = -diagonal * (a_r + a_i);
    samples[high3 + 1] = -diagonal * (a_i - a_r);
}
