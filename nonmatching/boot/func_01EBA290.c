/*
 * USA boot SCUS_976.15, func_01EBA290. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with pinned, -O2 -G0, pinned GNU as and SN ld.
 * Linked 132/132 bytes. 29 differing words, first at +0xC.
 * Updates four interleaved complex values with the negative-sign four-point
 * transform, preserving the two stages of single-precision sums and
 * differences.
 * Use the paired positive-sign kernel to isolate the common arithmetic
 * scheduling before adjusting result-store grouping.
 * This attempt remains outside accepted boot C.
 */
void func_01EBA290(float *samples)
{
    float diff_re02 = samples[0] - samples[4];
    float re02 = samples[0] + samples[4];
    float diff_im02 = samples[1] - samples[5];
    float im02 = samples[1] + samples[5];
    float diff_re13 = samples[2] - samples[6];
    float re13 = samples[2] + samples[6];
    float diff_im13 = samples[3] - samples[7];
    float im13 = samples[3] + samples[7];

    samples[0] = re02 + re13;
    samples[1] = im02 + im13;
    samples[2] = diff_re02 + diff_im13;
    samples[3] = diff_im02 - diff_re13;
    samples[4] = re02 - re13;
    samples[5] = im02 - im13;
    samples[6] = diff_re02 - diff_im13;
    samples[7] = diff_im02 + diff_re13;
}
