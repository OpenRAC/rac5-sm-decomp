/* USA boot at 0x01EB51B8. Isolated pinned/pinned link emitted 1088 bytes for a 1080-byte
 * retail body. 271 word positions differ, starting at +0x0.
 * Reconstruct the original simultaneous row outputs and lifetimes in the 8x8 workspace.
 * Reconcile the wrapper contract after checking all address-taken uses.
 */

/* Fixed-point inverse DCT with duplicated output samples in adjacent rows. */

static __inline__ int scaled_product(int coefficient, int factor)
{
    return (int)((unsigned int)coefficient * (unsigned int)factor) >> 11;
}

static __inline__ void inverse_dct8(int x0, int x1, int x2, int x3, int x4,
                                    int x5, int x6, int x7, int *out, int step)
{
    int sum26 = x2 + x6;
    int sum04 = x0 + x4;
    int diff04 = x0 - x4;
    int even = scaled_product(x2 - x6, 2896) - sum26;
    int sum17 = x1 + x7;
    int sum53 = x5 + x3;
    int diff17 = x1 - x7;
    int diff53 = x5 - x3;
    int sum = sum17 + sum53;
    int common = scaled_product(diff53 + diff17, 3784);
    int odd0 = scaled_product(diff53, -5352) + common - sum;
    int odd1 = scaled_product(sum17 - sum53, 2896) - odd0;
    int odd2 = scaled_product(diff17, 2217) - common + odd1;

    out[0 * step] = sum04 + sum26 + sum;
    out[7 * step] = sum04 + sum26 - sum;
    out[1 * step] = diff04 + even + odd0;
    out[6 * step] = diff04 + even - odd0;
    out[2 * step] = diff04 - even + odd1;
    out[5 * step] = diff04 - even - odd1;
    out[3 * step] = sum04 - sum26 - odd2;
    out[4 * step] = sum04 - sum26 + odd2;
}

static __inline__ unsigned int duplicate_bytes(int a, int b)
{
    unsigned int pair = (((a + 127) >> 8) & 255U) |
                        ((((b + 127) >> 8) & 255U) << 16);
    return pair | (pair << 8);
}

void func_01EB51B8(unsigned int *out, int stride,
                   const short *coefficients, const int *multipliers)
{
    int block[64];
    int column;
    int row;
    unsigned int *next_row = (unsigned int *)((char *)out + stride);

    for (column = 0; column < 8; column++) {
        const short *c = coefficients + column;
        const int *q = multipliers + column;
        int dc = scaled_product(c[0], q[0]);

        if ((c[8] | c[16] | c[24] | c[32] | c[40] | c[48] | c[56]) == 0) {
            for (row = 0; row < 8; row++)
                block[row * 8 + column] = dc;
        } else {
            inverse_dct8(dc, scaled_product(c[8], q[8]), scaled_product(c[16], q[16]),
                         scaled_product(c[24], q[24]), scaled_product(c[32], q[32]),
                         scaled_product(c[40], q[40]), scaled_product(c[48], q[48]),
                         scaled_product(c[56], q[56]), block + column, 8);
        }
    }

    for (row = 0; row < 8; row++) {
        const int *in = block + 8 * row;
        int pixels[8];
        unsigned int a, b, c, d;
        inverse_dct8(in[0], in[1], in[2], in[3], in[4], in[5], in[6], in[7], pixels, 1);
        a = duplicate_bytes(pixels[0], pixels[1]);
        b = duplicate_bytes(pixels[2], pixels[3]);
        c = duplicate_bytes(pixels[4], pixels[5]);
        d = duplicate_bytes(pixels[6], pixels[7]);
        out[0] = a;
        out[1] = b;
        out[2] = c;
        out[3] = d;
        next_row[0] = a;
        next_row[1] = b;
        next_row[3] = d;
        next_row[2] = c;
        out = (unsigned int *)((char *)out + 2 * stride);
        next_row = (unsigned int *)((char *)next_row + 2 * stride);
    }
}
