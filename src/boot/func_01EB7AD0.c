/* RAC5 role
 * Symbol: func_01EB7AD0
 * Name: FinishBlockRotated
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs the remaining passes of a block of the second kind without
 *   recursion. It works on the two halves of the block in parallel and divides
 *   the part size by four until the parts have at most 128 values, which are
 *   then transformed completely.
 * Evidence: func_01EB7E08 and func_01EB8188 are the two kinds of passes,
 *   func_01EB9F58 and func_01EBA318 finish parts of 64 or 128 values. Every
 *   call is made once for each half.
 * Scope: SCUS_976.15, BOOT 0x01EB7AD0, one placement
 */

/* USA boot 0x01EB7AD0, 820 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
extern void func_01EB7E08(int count, float *samples, const float *weights);
extern void func_01EB8188(int count, float *samples, const float *weights);
extern void func_01EB9F58(int count, float *samples, int weight_count, const float *weights);
extern void func_01EBA318(int count, float *samples, int weight_count, const float *weights);

void func_01EB7AD0(int count, float *samples, int weight_count, const float *weights)
{
    int at;
    int stride;
    int part;
    int half;

    half = count >> 1;
    part = count >> 2;
    while (part > 128) {
        for (stride = part; stride < half; stride *= 4) {
            for (at = stride - part; at < half; at += 2 * stride) {
                func_01EB7E08(part, samples + at, weights + (weight_count - (part >> 1)));
                func_01EB7E08(part, samples + (half + at),
                              weights + (weight_count - (part >> 1)));
            }
            for (at = 2 * stride - part; at < half; at += 4 * stride) {
                func_01EB8188(part, samples + at, weights + (weight_count - part));
                func_01EB8188(part, samples + (half + at), weights + (weight_count - part));
            }
        }
        part >>= 2;
    }
    for (stride = part; stride < half; stride *= 4) {
        for (at = stride - part; at < half; at += 2 * stride) {
            func_01EB7E08(part, samples + at, weights + (weight_count - (part >> 1)));
            func_01EB9F58(part, samples + at, weight_count, weights);
            func_01EB7E08(part, samples + (half + at), weights + (weight_count - (part >> 1)));
            func_01EB9F58(part, samples + (half + at), weight_count, weights);
        }
        for (at = 2 * stride - part; at < half; at += 4 * stride) {
            func_01EB8188(part, samples + at, weights + (weight_count - part));
            func_01EBA318(part, samples + at, weight_count, weights);
            func_01EB8188(part, samples + (half + at), weights + (weight_count - part));
            func_01EBA318(part, samples + (half + at), weight_count, weights);
        }
    }
}
