void func_01EBA3E8(int length, float *samples, int span, const float *table)
{
    int half = length >> 1;
    int step = span / length;

    if (half > 1) {
        float *front = samples + 1;
        float *back = samples + length - 1;
        const float *left = table;
        const float *right = table + span;
        int remaining = half - 1;
        do {
            float a, b, x, y, sum, difference;
            left += step;
            right -= step;
            b = *right;
            a = *left;
            x = *front;
            y = *back;
            sum = a + b;
            difference = a - b;
            *front++ = difference * x + sum * y;
            *back-- = sum * x - difference * y;
        } while (--remaining != 0);
    }
    samples[half] *= table[0];
}

/*
 * USA boot func_01EBA3E8, 0x01EBA3E8..0x01EBA494.
 * Applies paired updates to the float sample range and scales the midpoint.
 * The source retains the observed signed division and arithmetic grouping
 * for the caller's valid input range.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler produces a
 * 180-byte body against 172 retail bytes. First differing word +0x8, 43
 * differing words including excess or missing text.
 * The pinned route adds a division guard. The entry comparison and the
 * floating-point schedule also differ. Retry a measured per-source no-zero-
 * division route before investigating the pointer and floating-point
 * lifetimes.
 */
