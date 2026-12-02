/* USA boot at 0x01EB5EE8. Isolated pinned/pinned link emitted 760 bytes for a 752-byte
 * retail body. 184 word positions differ, starting at +0x0.
 * Revisit induction-variable lifetimes in the four-pair swap block. The retained forms
 * under pinned and gnu-ee-trial produce identical linked text.
 */

/* In-place bit reversal of interleaved complex coefficients. */

static __inline__ void swap_pair(float *a, int i, int j)
{
    float re = a[i];
    float im = a[i + 1];
    float other_re = a[j];
    float other_im = a[j + 1];
    a[i] = other_re;
    a[i + 1] = other_im;
    a[j] = re;
    a[j + 1] = im;
}

void func_01EB5EE8(int length, int *offsets, float *a)
{
    int m = 1;
    int i, j, x, y;
    int row;

    offsets[0] = 0;
    while (8 * m < length) {
        length >>= 1;
        for (j = 0; j < m; j++)
            offsets[m + j] = offsets[j] + length;
        m <<= 1;
    }
    row = 2 * m;
    if (8 * m == length) {
        for (i = 0; i < m; i++) {
            for (j = 0; j < i; j++) {
                x = 2 * j + offsets[i];
                y = 2 * i + offsets[j];
                swap_pair(a, x, y);
                x += row;
                y += 2 * row;
                swap_pair(a, x, y);
                x += row;
                y -= row;
                swap_pair(a, x, y);
                x += row;
                y += 2 * row;
                swap_pair(a, x, y);
            }
            x = 2 * i + offsets[i] + row;
            swap_pair(a, x, x + row);
        }
    } else {
        for (i = 1; i < m; i++) {
            for (j = 0; j < i; j++) {
                x = 2 * j + offsets[i];
                y = 2 * i + offsets[j];
                swap_pair(a, x, y);
                swap_pair(a, x + row, y + row);
            }
        }
    }
}
