/* SCUS_976.15 boot 0x01EB9E70. Applies an initial transform pass and then dispatches four
 * quarter ranges when the count exceeds 512. The second range calls a
 * different worker. Smaller counts use the base-case helper.
 * Measured 12 December 2026: all 232 body bytes are exact with the pinned
 * compiler, -fexceptions and the GNU assembler; each relocated symbol
 * resolves to one retail address. Rebuilt tools; unaccepted witness.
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
