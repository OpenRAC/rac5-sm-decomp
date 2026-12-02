/* USA boot 0x01EB55F0. Dequantize and transform a motion residual block.
 * gnu-ee-trial with pinned. 1060/1076 linked bytes.
 * First differing word at +0x0. Fuse strided dequantization with butterfly expansion and compare the row store order.
 */
extern const int D_01F24F80[][8][8];

static inline int fixed_product(int value, int scale)
{
    return (int)((unsigned int)value * (unsigned int)scale) >> 11;
}

static inline void butterfly(const int values[8], int out[8])
{
    int even0 = values[0] + values[4];
    int even1 = values[0] - values[4];
    int even2 = values[2] + values[6];
    int even3 = fixed_product(values[2] - values[6], 2896) - even2;
    int odd0 = values[1] + values[7];
    int odd1 = values[1] - values[7];
    int odd2 = values[5] + values[3];
    int odd3 = values[5] - values[3];
    int odd_sum = odd0 + odd2;
    int odd_mix = fixed_product(odd1 + odd3, 3784);
    int odd4 = fixed_product(odd3, -5352) + odd_mix - odd_sum;
    int odd5 = fixed_product(odd0 - odd2, 2896) - odd4;
    int odd6 = fixed_product(odd1, 2217) - odd_mix + odd5;

    out[0] = even0 + even2 + odd_sum;
    out[7] = even0 + even2 - odd_sum;
    out[1] = even1 + even3 + odd4;
    out[6] = even1 + even3 - odd4;
    out[2] = even1 - even3 + odd5;
    out[5] = even1 - even3 - odd5;
    out[4] = even0 - even2 + odd6;
    out[3] = even0 - even2 - odd6;
}

void FastmIDCT8x8WithMotion(unsigned char *dst, int stride,
                            const short coefficients[8][8], unsigned int quantizer,
                            const unsigned char *prediction)
{
    int work[8][8];
    const int (*quant)[8] = D_01F24F80[quantizer];
    int col;
    int row;
    int values[8];
    int output[8];

    for (col = 0; col < 8; ++col) {
        if (!(coefficients[1][col] | coefficients[2][col] | coefficients[3][col] |
              coefficients[4][col] | coefficients[5][col] | coefficients[6][col] |
              coefficients[7][col])) {
            int dc = fixed_product(coefficients[0][col], quant[0][col]);
            for (row = 0; row < 8; ++row)
                work[row][col] = dc;
        } else {
            for (row = 0; row < 8; ++row)
                values[row] = fixed_product(coefficients[row][col], quant[row][col]);
            butterfly(values, output);
            for (row = 0; row < 8; ++row)
                work[row][col] = output[row];
        }
    }

    for (row = 0; row < 8; ++row) {
        butterfly(work[row], output);
        dst[0] = prediction[0] + ((output[0] + 127) >> 8);
        dst[7] = prediction[7] + ((output[7] + 127) >> 8);
        dst[1] = prediction[1] + ((output[1] + 127) >> 8);
        dst[6] = prediction[6] + ((output[6] + 127) >> 8);
        dst[2] = prediction[2] + ((output[2] + 127) >> 8);
        dst[5] = prediction[5] + ((output[5] + 127) >> 8);
        dst[4] = prediction[4] + ((output[4] + 127) >> 8);
        dst[3] = prediction[3] + ((output[3] + 127) >> 8);
        dst += stride;
        prediction += 8;
    }
}
