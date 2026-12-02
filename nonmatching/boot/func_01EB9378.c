/*
 * Isolated SN link, gnu-ee-trial (-O2 -G0). 568 bytes for a 560-byte body.
 * 138 differing words, first at +0x4.
 * Establish floating-point temporary lifetimes while keeping the
 * measured evaluation order.
 */
/* USA boot: perform a 16-float terminal FFT butterfly in place. */
void func_01EB9378(float *a, const float *w)
{
    float r0 = a[0] - a[9], i0 = a[1] + a[8];
    float r0b = a[0] + a[9], i0b = a[1] - a[8];
    float r1 = a[2] - a[11], i1 = a[3] + a[10];
    float r1b = a[2] + a[11], i1b = a[3] - a[10];
    float r2 = a[4] - a[13], i2 = a[5] + a[12];
    float r2b = a[4] + a[13], i2b = a[5] - a[12];
    float r3 = a[6] - a[15], i3 = a[7] + a[14];
    float r3b = a[6] + a[15], i3b = a[7] - a[14];
    float diagonal = w[1], cosine = w[4], sine = w[5];
    float x1 = cosine * r1 - sine * i1;
    float y1 = cosine * i1 + sine * r1;
    float x2 = diagonal * (r2 - i2);
    float y2 = diagonal * (i2 + r2);
    float x3 = sine * r3 - cosine * i3;
    float y3 = sine * i3 + cosine * r3;
    float x1b = sine * r1b - cosine * i1b;
    float y1b = sine * i1b + cosine * r1b;
    float x2b = diagonal * (r2b - i2b);
    float y2b = diagonal * (i2b + r2b);
    float x3b = cosine * r3b - sine * i3b;
    float y3b = cosine * i3b + sine * r3b;
    float p, q, r, s;

    p = r0 + x2;
    q = i0 + y2;
    r = x1 + x3;
    s = y1 + y3;
    a[2] = p - r;
    a[0] = p + r;
    a[3] = q - s;
    a[1] = q + s;

    p = r0 - x2;
    q = i0 - y2;
    r = x1 - x3;
    s = y1 - y3;
    a[6] = p + s;
    a[7] = q - r;
    a[4] = p - s;
    a[5] = q + r;

    p = r0b - y2b;
    q = i0b + x2b;
    r = x1b - x3b;
    s = y1b - y3b;
    a[10] = p - r;
    a[8] = p + r;
    a[11] = q - s;
    a[9] = q + s;

    p = r0b + y2b;
    q = i0b - x2b;
    r = x1b + x3b;
    s = y1b + y3b;
    a[13] = q + r;
    a[12] = p - s;
    a[14] = p + s;
    a[15] = q - r;
}
