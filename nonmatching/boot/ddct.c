/* USA BOOT ddct at 0x01EB5A78. Reconstructed in-place cosine transform.
 * The 588-byte body includes the return delay slot. A separate four-byte
 * zero alignment word precedes its first helper at 0x01EB5CC8.
 * Measured 9 December 2026 with rebuilt default GNU EE tools, -O2 -G0
 * and the pinned SN linker. Reusing the edge value in both directions
 * reproduces the forward butterfly's register allocation and schedule.
 * This body linked byte for byte in a complete USA BOOT reconstruction.
 * Pinned compiler qualification is pending.
 */
extern void func_01EB5CC8(int count, int *work, float *weights);
extern void func_01EB9760(int count, int *work, float *cosines);
extern void func_01EB9C90(int count, float *data, int cos_count, const float *cosines);
extern void func_01EB9A18(int count, float *data, int *work, int weight_count, const float *weights);
extern void func_01EBA3E8(int count, float *data, int cos_count, const float *cosines);
extern void func_01EB9870(int count, float *data, int *work, int weight_count, const float *weights);
extern void func_01EB9BC0(int count, float *data, int cos_count, const float *cosines);

void ddct(int count, int direction, float *data, int *work, float *weights)
{
    int weight_count = work[0];
    int cos_count;
    int i;
    float edge;
    float *cosines;

    if ((weight_count << 2) < count) {
        weight_count = count >> 2;
        func_01EB5CC8(weight_count, work, weights);
    }
    cos_count = work[1];
    if (cos_count < count) {
        cos_count = count;
        func_01EB9760(cos_count, work, weights + weight_count);
    }

    if (direction < 0) {
        edge = data[count - 1];
        for (i = count - 2; i >= 2; i -= 2) {
            float even = data[i];
            float odd = data[i - 1];
            data[i + 1] = even - odd;
            data[i] = even + odd;
        }
        data[1] = data[0] - edge;
        data[0] += edge;
        if (count > 4) {
            func_01EB9C90(count, data, cos_count, weights + weight_count);
            func_01EB9A18(count, data, work + 2, weight_count, weights);
        } else if (count == 4) {
            func_01EB9A18(4, data, work + 2, weight_count, weights);
        }
    }

    cosines = weights + weight_count;
    func_01EBA3E8(count, data, cos_count, cosines);
    if (direction >= 0) {
        float first;
        float second;

        if (count > 4) {
            func_01EB9870(count, data, work + 2, weight_count, weights);
            func_01EB9BC0(count, data, cos_count, cosines);
        } else if (count == 4) {
            func_01EB9870(4, data, work + 2, weight_count, weights);
        }
        first = data[0];
        second = data[1];
        data[0] = first + second;
        edge = first - second;
        for (i = 2; i < count; i += 2) {
            float even = data[i];
            float odd = data[i + 1];
            data[i - 1] = even - odd;
            data[i] = even + odd;
        }
        data[count - 1] = edge;
    }
}
