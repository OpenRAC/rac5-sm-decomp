/* RAC5 role
 * Symbol: func_01EB5EE8
 * Name: ReverseBits
 * Kind: descriptive
 * Subsystem: Math / Fast Fourier transform
 * Confidence: high
 * Behavior: Puts the complex values of a transform into bit-reversed order.
 *   First builds the table of reversed block offsets, then swaps the pairs of
 *   values in place, with one pattern when the number of complex values is an
 *   even power of two and one for the others.
 * Evidence: The complex transform at 0x01EB9870 calls it after its butterfly
 *   stages with the length, the offset table and the data. The offsets double
 *   with every halving of the length.
 * Scope: SCUS_976.15, BOOT 0x01EB5EE8, one placement
 */

/* USA boot 0x01EB5EE8, 752 bytes. Reconstructed from the game program; the
 * routine has the structure of the public Ooura FFT package (see
 * THIRD_PARTY_NOTICES.md).
 */
void func_01EB5EE8(int count, int *order, float *data)
{
    int length = count;
    int blocks = 1;
    int stride;
    int first;
    int second;
    int i;
    int j;
    float first_real;
    float first_imaginary;
    float second_real;
    float second_imaginary;

    order[0] = 0;
    while ((blocks << 3) < length) {
        length >>= 1;
        for (j = 0; j < blocks; j++)
            order[blocks + j] = order[j] + length;
        blocks <<= 1;
    }
    stride = 2 * blocks;
    if ((blocks << 3) == length) {
        for (i = 0; i < blocks; i++) {
            for (j = 0; j < i; j++) {
                first = 2 * j + order[i];
                second = 2 * i + order[j];
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += 2 * stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second -= stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += 2 * stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
            }
            first = 2 * i + stride + order[i];
            second = first + stride;
            first_real = data[first];
            first_imaginary = data[first + 1];
            second_real = data[second];
            second_imaginary = data[second + 1];
            data[first] = second_real;
            data[first + 1] = second_imaginary;
            data[second] = first_real;
            data[second + 1] = first_imaginary;
        }
    } else {
        for (i = 1; i < blocks; i++) {
            for (j = 0; j < i; j++) {
                first = 2 * j + order[i];
                second = 2 * i + order[j];
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
            }
        }
    }
}
