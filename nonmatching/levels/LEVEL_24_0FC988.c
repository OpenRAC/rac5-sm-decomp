/* USA LEVEL_24.REL:0x0FC988, 168-byte complex rotation loop.
 * Isolated link with the pinned compiler: 168/168 bytes, 19 differing words, first at +0xC.
 * Reopen with the next output group and next coefficient row kept live
 * across the inner loop, then compare the two pointer tests.
 */
static __inline__ void rotate(float *value, float cosine, float sine)
{
    float real = value[0];
    float imaginary = value[1];
    float cosine_real = cosine * real;
    float sine_imaginary = sine * imaginary;
    float cosine_imaginary = cosine * imaginary;
    float sine_real = sine * real;

    value[1] = cosine_imaginary + sine_real;
    value[0] = cosine_real - sine_imaginary;
}

void func_0FC988(float *values, const float *table, int groups)
{
    float *first = values + 4;
    float *limit = first + groups * 4;
    const float *row = table + 6;

    rotate(values, values[2], values[3]);
    do {
        float *end = first + 4;
        float *current = first;
        const float *next_row = row + 16;
        const float *rotation = row + 12;

        do {
            rotate(current, rotation[0], rotation[1]);
            current += 2;
            rotation += 2;
        } while (current != end);
        first = end;
        row = next_row;
    } while (first != limit);
}
