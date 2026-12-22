/* RAC5 role
 * Symbol: ddct
 * Name: ddct
 * Kind: recovered
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Runs a discrete cosine transform of the given length in place,
 *   forward or inverse by the sign of the direction. Extends the weight and
 *   cosine tables first when they are too short.
 * Evidence: The boot symbol table names this address. The work array starts
 *   with both table lengths. func_01EB9A18 and func_01EB9870 run the complex
 *   transforms.
 * Scope: SCUS_976.15, BOOT 0x01EB5A78, one placement
 */

/* USA boot 0x01EB5A78, 588 bytes. Reconstructed from the retail code; the
 * routine of the same name in the public Ooura FFT package has the same
 * structure (see THIRD_PARTY_NOTICES.md).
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
