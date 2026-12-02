/* USA boot 0x01EB8640. In-place transform of sixteen interleaved complex values.
 * The gnu-ee-trial-divpad isolated SN link emits 1488 bytes against 1248.
 * The first difference is at entry. Reopen with a split between the column
 * values kept in FPRs and the values materialized before the final stage.
 */
typedef struct {
    float real;
    float imag;
} TransformPair;

typedef struct {
    TransformPair sum;
    TransformPair difference;
    TransformPair positive;
    TransformPair negative;
} TransformStage;

static inline void split_column(const float *column, TransformStage *stage)
{
    float a_sum_real = column[0] + column[16];
    float a_sum_imag = column[1] + column[17];
    float b_sum_real = column[8] + column[24];
    float b_sum_imag = column[9] + column[25];
    float a_diff_real = column[0] - column[16];
    float a_diff_imag = column[1] - column[17];
    float b_diff_real = column[8] - column[24];
    float b_diff_imag = column[9] - column[25];

    stage->sum.real = a_sum_real + b_sum_real;
    stage->sum.imag = a_sum_imag + b_sum_imag;
    stage->difference.real = a_sum_real - b_sum_real;
    stage->difference.imag = a_sum_imag - b_sum_imag;
    stage->positive.real = a_diff_real + b_diff_imag;
    stage->positive.imag = a_diff_imag - b_diff_real;
    stage->negative.real = a_diff_real - b_diff_imag;
    stage->negative.imag = a_diff_imag + b_diff_real;
}

void func_01EB8640(float *data, const float *weights)
{
    TransformStage a, b, c, d;
    TransformPair b_positive, d_positive, b_negative, d_negative;
    float q = weights[1];
    float sin_small = q * weights[2];
    float cos_small = sin_small + weights[2];
    float center_pos_real, center_pos_imag, center_neg_real, center_neg_imag;
    float r0, i0, r1, i1;

    split_column(data, &a);
    split_column(data + 2, &b);
    split_column(data + 4, &c);
    split_column(data + 6, &d);

    b_positive.real = sin_small * b.positive.real - cos_small * b.positive.imag;
    b_positive.imag = sin_small * b.positive.imag + cos_small * b.positive.real;
    d_positive.real = cos_small * d.positive.real - sin_small * d.positive.imag;
    d_positive.imag = cos_small * d.positive.imag + sin_small * d.positive.real;
    b_negative.real = cos_small * b.negative.real - sin_small * b.negative.imag;
    b_negative.imag = cos_small * b.negative.imag + sin_small * b.negative.real;
    d_negative.real = sin_small * d.negative.real - cos_small * d.negative.imag;
    d_negative.imag = sin_small * d.negative.imag + cos_small * d.negative.real;

    center_pos_real = q * (c.positive.real + c.positive.imag);
    center_pos_imag = q * (c.positive.imag - c.positive.real);
    center_neg_real = q * (c.negative.real - c.negative.imag);
    center_neg_imag = q * (c.negative.imag + c.negative.real);

    r0 = a.positive.real - center_pos_real;
    i0 = a.positive.imag - center_pos_imag;
    r1 = b_positive.real - d_positive.real;
    i1 = b_positive.imag - d_positive.imag;
    data[24] = r0 + r1;
    data[25] = i0 + i1;
    data[26] = r0 - r1;
    data[27] = i0 - i1;

    r0 = a.negative.real + center_neg_real;
    i0 = a.negative.imag + center_neg_imag;
    r1 = b_negative.real + d_negative.real;
    i1 = b_negative.imag + d_negative.imag;
    data[16] = r0 + r1;
    data[17] = i0 + i1;
    data[18] = r0 - r1;
    data[19] = i0 - i1;

    r0 = a.positive.real + center_pos_real;
    i0 = a.positive.imag + center_pos_imag;
    r1 = b_positive.real + d_positive.real;
    i1 = b_positive.imag + d_positive.imag;
    data[28] = r0 - i1;
    data[29] = i0 + r1;
    data[30] = r0 + i1;
    data[31] = i0 - r1;

    r0 = a.negative.real - center_neg_real;
    i0 = a.negative.imag - center_neg_imag;
    r1 = b_negative.real - d_negative.real;
    i1 = b_negative.imag - d_negative.imag;
    data[20] = r0 - i1;
    data[21] = i0 + r1;
    data[22] = r0 + i1;
    data[23] = i0 - r1;

    r0 = a.difference.real - c.difference.imag;
    i0 = a.difference.imag + c.difference.real;
    r1 = b.difference.real - d.difference.imag;
    i1 = b.difference.imag + d.difference.real;
    data[8] = r0 + q * (r1 - i1);
    data[9] = i0 + q * (i1 + r1);
    data[10] = r0 - q * (r1 - i1);
    data[11] = i0 - q * (i1 + r1);

    r0 = a.difference.real + c.difference.imag;
    i0 = a.difference.imag - c.difference.real;
    r1 = b.difference.real + d.difference.imag;
    i1 = b.difference.imag - d.difference.real;
    {
        float sum = q * (i1 + r1);
        float difference = q * (r1 - i1);
        r1 = sum;
        i1 = difference;
    }
    data[12] = r0 - r1;
    data[13] = i0 + i1;
    data[14] = r0 + r1;
    data[15] = i0 - i1;

    r0 = a.sum.real + c.sum.real;
    i0 = a.sum.imag + c.sum.imag;
    r1 = b.sum.real + d.sum.real;
    i1 = b.sum.imag + d.sum.imag;
    data[0] = r0 + r1;
    data[1] = i0 + i1;
    data[2] = r0 - r1;
    data[3] = i0 - i1;

    r0 = a.sum.real - c.sum.real;
    i0 = a.sum.imag - c.sum.imag;
    r1 = b.sum.real - d.sum.real;
    i1 = b.sum.imag - d.sum.imag;
    data[4] = r0 - i1;
    data[5] = i0 + r1;
    data[6] = r0 + i1;
    data[7] = i0 - r1;
}
