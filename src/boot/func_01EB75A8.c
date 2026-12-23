/* RAC5 role
 * Symbol: func_01EB75A8
 * Name: TransformBlockRotated
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs a pass of the second kind over a block and then transforms
 *   its four quarters. Above 512 values the first and third quarter get a pass
 *   of the first kind and are split again, and the second and fourth quarter
 *   are handled by a call to this function; otherwise a routine without
 *   recursion finishes the block.
 * Evidence: func_01EB8188 and func_01EB7E08 are the two kinds of passes. The
 *   code for the first and third quarter does the same as func_01EB9E70. The
 *   weight offsets depend on the table size and the block size.
 * Scope: SCUS_976.15, BOOT 0x01EB75A8, one placement
 */

/* USA boot 0x01EB75A8, 528 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
extern void func_01EB7E08(int count, float *samples, const float *weights);
extern void func_01EB8188(int count, float *samples, const float *weights);
extern void func_01EB9E70(int count, float *samples, int weight_count, const float *weights);
extern void func_01EB77B8(int count, float *samples, int weight_count, const float *weights);
extern void func_01EB7AD0(int count, float *samples, int weight_count, const float *weights);

void func_01EB75A8(int count, float *samples, int weight_count, const float *weights);

/* The inline copy of func_01EB9E70: the first kind of pass and its four quarters. */
static __inline__ void transform_quarter(int count, float *samples, int weight_count,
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

void func_01EB75A8(int count, float *samples, int weight_count, const float *weights)
{
    int quarter;

    quarter = count >> 2;
    func_01EB8188(count, samples, weights + (weight_count - count));
    if (count > 512) {
        transform_quarter(quarter, samples, weight_count, weights);
        func_01EB75A8(quarter, samples + quarter, weight_count, weights);
        transform_quarter(quarter, samples + 2 * quarter, weight_count, weights);
        func_01EB75A8(quarter, samples + 3 * quarter, weight_count, weights);
    } else {
        func_01EB7AD0(count, samples, weight_count, weights);
    }
}
