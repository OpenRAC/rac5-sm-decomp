/*
 * Isolated SN link, gnu-ee-trial (-O2 -G0). 552 bytes for a 544-byte body.
 * 82 differing words, first at +0x40.
 * Review the floating-point expression grouping and the pointer
 * lifetimes in the table loop.
 */
/* USA boot: build the staged FFT twiddle table and initialize its lengths. */
extern float radcos(float);
extern float radsin(float);

void func_01EB5CC8(int length, int *sizes, float *table)
{
    int half, index, offset, next;
    float angle, diagonal, angle1, angle3;
    float *dest;
    const float *source;

    sizes[1] = 1;
    sizes[0] = length;
    if (length <= 2)
        return;

    half = length >> 1;
    angle = 0.7853981633974483f / (float)half;
    diagonal = radcos(angle * (float)half);
    table[1] = diagonal;
    table[0] = 1.0f;

    if (half >= 4) {
        table[2] = 0.5f / radcos(angle + angle);
        table[3] = 0.5f / radcos(angle * 6.0f);
    }
    for (index = 4; index < half; index += 4) {
        angle1 = angle * (float)index;
        dest = table + index;
        dest[0] = radcos(angle1);
        dest[1] = radsin(angle1);
        angle3 = angle * ((float)index * 3.0f);
        dest[2] = radcos(angle3);
        dest[3] = radsin(angle3);
    }

    offset = 0;
    while (half >= 3) {
        next = offset + half;
        half >>= 1;
        dest = table + next;
        dest[0] = 1.0f;
        dest[1] = diagonal;
        if (half >= 4) {
            dest[3] = 0.5f / table[offset + 6];
            dest[2] = 0.5f / table[offset + 4];
        }
        source = table + offset;
        for (index = 4; index < half; index += 4) {
            dest[index] = source[2 * index];
            dest[index + 1] = source[2 * index + 1];
            dest[index + 2] = source[2 * index + 2];
            dest[index + 3] = source[2 * index + 3];
        }
        offset = next;
    }
}
