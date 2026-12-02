/* SCUS_976.15 boot 0x01EB9BC0. Updates mirrored pairs in the real-transform buffer. The table
 * step uses signed division and the two samples are updated with opposite
 * real deltas. The callers supply a positive transform size.
 * Isolated SN link under pinned, as=pinned, -O2 -G0: 216 linked bytes,
 * 53 differing words, first at +0x0.
 * Measure the unguarded signed-division route independently, then compare the two accumulator lifetimes.
 */
void func_01EB9BC0(int count, float *samples, int weight_count,
                    const float *weights)
{
    int half = count >> 1;
    int step = (weight_count * 2) / half;
    int weight_index = 0;
    int j;

    for (j = 2; j < half; j += 2) {
        int k = count - j;
        float wr, wi, re, im, delta_real, delta_imag;

        weight_index += step;
        wr = 0.5f - weights[weight_count - weight_index];
        wi = weights[weight_index];
        re = samples[j] - samples[k];
        im = samples[j + 1] + samples[k + 1];
        delta_imag = wr * im + wi * re;
        delta_real = wr * re - wi * im;
        samples[j + 1] -= delta_imag;
        samples[j] -= delta_real;
        samples[k] += delta_real;
        samples[k + 1] -= delta_imag;
    }
}
