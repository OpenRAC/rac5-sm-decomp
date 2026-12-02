/* USA boot at 0x01EB7E08. Isolated pinned/pinned link emitted 820 bytes for a 896-byte
 * retail body. 224 word positions differ, starting at +0x0.
 * Use retail address induction and the observed float intermediate lifetimes to recover the
 * two reflected blocks without changing arithmetic grouping.
 */

/* Radix-4 butterfly using paired forward and reflected twiddle factors. */

static __inline__ void butterfly(float *a, float *b, float *c, float *d,
                                  float c_real, float c_imag, float d_real, float d_imag)
{
    float sum_ac_re = a[0] + c[0];
    float sum_ac_im = a[1] + c[1];
    float sum_bd_re = b[0] + d[0];
    float sum_bd_im = b[1] + d[1];
    float diff_ac_re = a[0] - c[0];
    float diff_ac_im = a[1] - c[1];
    float diff_bd_re = b[0] - d[0];
    float diff_bd_im = b[1] - d[1];
    float first_re = diff_ac_re - diff_bd_im;
    float first_im = diff_ac_im + diff_bd_re;
    float second_re = diff_ac_re + diff_bd_im;
    float second_im = diff_ac_im - diff_bd_re;

    a[0] = sum_ac_re + sum_bd_re;
    a[1] = sum_ac_im + sum_bd_im;
    b[0] = sum_ac_re - sum_bd_re;
    b[1] = sum_ac_im - sum_bd_im;
    c[0] = c_real * first_re - c_imag * first_im;
    c[1] = c_real * first_im + c_imag * first_re;
    d[1] = d_real * second_im - d_imag * second_re;
    d[0] = d_real * second_re + d_imag * second_im;
}

void func_01EB7E08(int length, float *samples, const float *twiddles)
{
    float *a = samples;
    int span = length >> 3;
    float *b = a + 2 * span;
    float *c = b + 2 * span;
    float *d = c + 2 * span;
    float re_ac = a[0] + c[0];
    float im_ac = a[1] + c[1];
    float re_bd = b[0] + d[0];
    float im_bd = b[1] + d[1];
    float dre_ac = a[0] - c[0];
    float dim_ac = a[1] - c[1];
    float dre_bd = b[0] - d[0];
    float dim_bd = b[1] - d[1];
    float root_half;
    int i;

    a[0] = re_ac + re_bd;
    a[1] = im_ac + im_bd;
    b[0] = re_ac - re_bd;
    b[1] = im_ac - im_bd;
    c[0] = dre_ac - dim_bd;
    c[1] = dim_ac + dre_bd;
    d[0] = dre_ac + dim_bd;
    d[1] = dim_ac - dre_bd;

    root_half = twiddles[1];
    for (i = 2; i < span; i += 2) {
        int reflected = 2 * span - i;
        float c_real = twiddles[2 * i];
        float c_imag = twiddles[2 * i + 1];
        float d_real = twiddles[2 * i + 2];
        float d_imag = -twiddles[2 * i + 3];
        butterfly(a + i, b + i, c + i, d + i, c_real, c_imag, d_real, d_imag);
        butterfly(a + reflected, b + reflected, c + reflected, d + reflected,
                  c_imag, c_real, d_imag, d_real);
    }

    a = samples + span;
    b = a + 2 * span;
    c = b + 2 * span;
    d = c + 2 * span;
    re_ac = a[0] + c[0];
    im_ac = a[1] + c[1];
    re_bd = b[0] + d[0];
    im_bd = b[1] + d[1];
    dre_ac = a[0] - c[0];
    dim_ac = a[1] - c[1];
    dre_bd = b[0] - d[0];
    dim_bd = b[1] - d[1];
    a[0] = re_ac + re_bd;
    a[1] = im_ac + im_bd;
    b[0] = re_ac - re_bd;
    b[1] = im_ac - im_bd;
    {
        float u = dre_ac - dim_bd;
        float v = dim_ac + dre_bd;
        c[0] = root_half * (u - v);
        c[1] = root_half * (v + u);
        u = dre_ac + dim_bd;
        v = dim_ac - dre_bd;
        d[1] = -root_half * (v - u);
        d[0] = -root_half * (u + v);
    }
}
