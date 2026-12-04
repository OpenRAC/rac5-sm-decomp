/* USA boot 0x01EB5A78. Independently recovered in-place cosine transform.
 * The pinned isolated SN link emits 588 bytes with five differing words,
 * first at +0x1A0. The forward butterfly keeps its first input in a
 * different FPR and schedules the sum and difference in the other order.
 * Reopen with evidence from allocation or scheduling dumps of that pair.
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
        float dc;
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
        dc = first - second;
        for (i = 2; i < count; i += 2) {
            float even = data[i];
            float odd = data[i + 1];
            data[i - 1] = even - odd;
            data[i] = even + odd;
        }
        data[count - 1] = dc;
    }
}
