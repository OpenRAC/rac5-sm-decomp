/* RAC5 role
 * Symbol: func_01EB77B8
 * Name: FinishBlock
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs the remaining passes of a block of the first kind without
 *   recursion. It divides the part size by four until the parts have at most
 *   128 values. At each size it runs passes of the first and second kind over
 *   the parts that need them, and the smallest parts are then transformed
 *   completely.
 * Evidence: func_01EB7E08 and func_01EB8188 are the two kinds of passes,
 *   func_01EB9F58 and func_01EBA318 finish parts of 64 or 128 values. The loop
 *   bounds give each part exactly one treatment at each size.
 * Scope: SCUS_976.15, BOOT 0x01EB77B8, one placement
 */

/* USA boot 0x01EB77B8, 788 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
extern void func_01EB7E08(int count, float *samples, const float *weights);
extern void func_01EB8188(int count, float *samples, const float *weights);
extern void func_01EB9F58(int count, float *samples, int weight_count, const float *weights);
extern void func_01EBA318(int count, float *samples, int weight_count, const float *weights);

void func_01EB77B8(int count, float *samples, int weight_count, const float *weights)
{
    int at;
    int stride;
    int part;

    part = count >> 2;
    while (part > 128) {
        for (stride = part; stride < count; stride *= 4) {
            for (at = stride - part; at < count; at += 4 * stride) {
                func_01EB7E08(part, samples + at, weights + (weight_count - (part >> 1)));
                func_01EB8188(part, samples + (stride + at), weights + (weight_count - part));
                func_01EB7E08(part, samples + (2 * stride + at),
                              weights + (weight_count - (part >> 1)));
            }
        }
        func_01EB7E08(part, samples + (count - part), weights + (weight_count - (part >> 1)));
        part >>= 2;
    }
    for (stride = part; stride < count; stride *= 4) {
        for (at = stride - part; at < count; at += 4 * stride) {
            func_01EB7E08(part, samples + at, weights + (weight_count - (part >> 1)));
            func_01EB9F58(part, samples + at, weight_count, weights);
            func_01EB8188(part, samples + (stride + at), weights + (weight_count - part));
            func_01EBA318(part, samples + (stride + at), weight_count, weights);
            func_01EB7E08(part, samples + (2 * stride + at),
                          weights + (weight_count - (part >> 1)));
            func_01EB9F58(part, samples + (2 * stride + at), weight_count, weights);
        }
    }
    func_01EB7E08(part, samples + (count - part), weights + (weight_count - (part >> 1)));
    func_01EB9F58(part, samples + (count - part), weight_count, weights);
}
