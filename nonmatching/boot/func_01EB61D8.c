/* USA boot at 0x01EB61D8. Isolated pinned/pinned link emitted 948 bytes for a 932-byte
 * retail body. 230 word positions differ, starting at +0x0.
 * Recover the float load/negation order and the three overlapping index lifetimes in the
 * four-swap branch.
 */

/* In-place bit reversal with conjugation of complex coefficients. */

static __inline__ void swap_conjugate(float *a, int i, int j)
{
    float re = a[i];
    float im = a[i + 1];
    float other_re = a[j];
    float other_im = a[j + 1];
    a[i] = other_re;
    a[i + 1] = -other_im;
    a[j] = re;
    a[j + 1] = -im;
}

void func_01EB61D8(int length, int *offsets, float *a)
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
                swap_conjugate(a, x, y);
                x += row;
                y += 2 * row;
                swap_conjugate(a, x, y);
                x += row;
                y -= row;
                swap_conjugate(a, x, y);
                x += row;
                y += 2 * row;
                swap_conjugate(a, x, y);
            }
            x = 2 * i + offsets[i];
            a[x + 1] = -a[x + 1];
            swap_conjugate(a, x + row, x + 2 * row);
            a[x + 3 * row + 1] = -a[x + 3 * row + 1];
        }
    } else {
        a[1] = -a[1];
        a[row + 1] = -a[row + 1];
        for (i = 1; i < m; i++) {
            for (j = 0; j < i; j++) {
                x = 2 * j + offsets[i];
                y = 2 * i + offsets[j];
                swap_conjugate(a, x, y);
                swap_conjugate(a, x + row, y + row);
            }
            x = 2 * i + offsets[i];
            a[x + 1] = -a[x + 1];
            a[x + row + 1] = -a[x + row + 1];
        }
    }
}
