/* RAC5 role
 * Symbol: func_01EB61D8
 * Name: ReorderAndConjugate
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Puts complex samples into bit-reversed order in place and
 *   negates every imaginary part. It first builds the table of row offsets in
 *   the integer work array and then exchanges the pairs, with separate code
 *   for block sizes that are an even or an odd power of two.
 * Evidence: The backward complex transform calls this address after its
 *   passes for more than 32 values. The structure is that of the same routine
 *   in the public Ooura FFT package.
 * Scope: SCUS_976.15, BOOT 0x01EB61D8, one placement
 */

/* USA boot 0x01EB61D8, 932 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EB61D8(int count, int *offsets, float *samples)
{
    int first, second;
    int column, row, length, size, step;
    float first_r, first_i, second_r, second_i;

    offsets[0] = 0;
    length = count;
    size = 1;
    while ((size << 3) < length) {
        length >>= 1;
        for (column = 0; column < size; column++)
            offsets[size + column] = offsets[column] + length;
        size <<= 1;
    }
    step = 2 * size;
    if ((size << 3) == length) {
        for (row = 0; row < size; row++) {
            for (column = 0; column < row; column++) {
                first = 2 * column + offsets[row];
                second = 2 * row + offsets[column];
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += 2 * step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second -= step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += 2 * step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
            }
            second = 2 * row + offsets[row];
            samples[second + 1] = -samples[second + 1];
            first = second + step;
            second = first + step;
            first_r = samples[first];
            first_i = -samples[first + 1];
            second_r = samples[second];
            second_i = -samples[second + 1];
            samples[first] = second_r;
            samples[first + 1] = second_i;
            samples[second] = first_r;
            samples[second + 1] = first_i;
            second += step;
            samples[second + 1] = -samples[second + 1];
        }
    } else {
        samples[1] = -samples[1];
        samples[step + 1] = -samples[step + 1];
        for (row = 1; row < size; row++) {
            for (column = 0; column < row; column++) {
                first = 2 * column + offsets[row];
                second = 2 * row + offsets[column];
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
            }
            second = 2 * row + offsets[row];
            samples[second + 1] = -samples[second + 1];
            samples[second + step + 1] = -samples[second + step + 1];
        }
    }
}
