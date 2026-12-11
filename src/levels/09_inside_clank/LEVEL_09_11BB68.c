/* LEVEL_09:0x11BB68 -- copy of the LEVEL_01_122540.c source, with this module's local names: cube root: reduce the exponent by three, evaluate a rational approximation on the mantissa and rebuild the exponent. */
typedef union {
    float f;
    unsigned int u;
} Bits;

float func_122540(float x)
{
    Bits v;
    Bits r;
    unsigned int e;
    unsigned int q;
    float y;
    float y2;
    float y3;
    float y4;
    float num;
    float den;

    v.f = x;
    e = (v.u >> 23) & 0xFF;
    q = (e + 2) / 3;
    v.u = (v.u & 0x807FFFFF) | ((e - q * 3 + 0x7E) << 23);
    y = v.f;
    y2 = y * y;
    y3 = y * y2;
    y4 = y2 * y2;
    num = y4 * 45.25483322143555f + y3 * 192.2798309326172f + y2 * 119.16548156738281f + y * 13.432501792907715f + 0.1636161208152771f;
    den = y4 * 14.80884075164795f + y3 * 151.97140502929688f + y2 * 168.5254364013672f + y * 33.99059295654297f + 1.0f;
    r.f = num / den;
    r.u = ((q + 0x54) << 23) | (r.u & 0x7FFFFF);
    return r.f;
}
