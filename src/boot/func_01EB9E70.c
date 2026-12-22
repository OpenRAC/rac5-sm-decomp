/* RAC5 role
 * Symbol: func_01EB9E70
 * Name: SplitRadixTransformPass
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs one split-radix pass over the samples and then transforms the
 *   four quarters. Above 512 values it calls itself for three quarters and a
 *   separate routine for the second one; otherwise a base routine finishes the
 *   block.
 * Evidence: func_01EB9870 and func_01EB9A18 call this body on quarter ranges.
 *   The weight pointer passed to func_01EB7E08 depends on the table size and
 *   the quarter length.
 * Scope: SCUS_976.15, BOOT 0x01EB9E70, one placement
 */

/* USA boot 0x01EB9E70, 232 bytes. Reconstructed from the retail code; compared
 * with the public Ooura FFT package named in THIRD_PARTY_NOTICES.md.
 */
extern void func_01EB7E08(int count, float *samples, const float *weights);
extern void func_01EB75A8(int count, float *samples, int weight_count,
                          const float *weights);
extern void func_01EB77B8(int count, float *samples, int weight_count,
                          const float *weights);

void func_01EB9E70(int count, float *samples, int weight_count,
                    const float *weights)
{
    int quarter = count >> 2;

    func_01EB7E08(count, samples, weights + (weight_count - 2 * quarter));
    if (count > 512) {
        func_01EB9E70(quarter, samples, weight_count, weights);
        func_01EB75A8(quarter, samples + quarter, weight_count, weights);
        func_01EB9E70(quarter, samples + 2 * quarter, weight_count, weights);
        func_01EB9E70(quarter, samples + 3 * quarter, weight_count, weights);
    } else {
        func_01EB77B8(count, samples, weight_count, weights);
    }
}
