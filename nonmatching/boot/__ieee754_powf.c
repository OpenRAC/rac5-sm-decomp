/* USA boot 0x01EA0250. Isolated sdk-divpad/ee-sdk body 2128 bytes.
 * First differing word at +0x4.
 * Compare the log high/low float lifetime and div scheduling after the route is constrained by
 * the retail prologue.
 */
/*
 * SCUS_976.15 implementation of the fdlibm single-precision power kernel.
 * Control flow and coefficients reconstructed from the retail body.
 * The three pairs of range-reduction constants are separate read-only arrays.
 */
extern float __ieee754_sqrtf(float);
extern float retail_fabsf(float) __asm__("fabsf");
extern float scalbnf(float, int);

extern const float D_01F21108[2];
extern const float D_01F21110[2];
extern const float D_01F21118[2];
extern const float D_01F2118C;

union FloatWord {
    float value;
    int bits;
};

static __inline__ int float_bits(float value)
{
    union FloatWord word;
    word.value = value;
    return word.bits;
}

static __inline__ float from_bits(int bits)
{
    union FloatWord word;
    word.bits = bits;
    return word.value;
}

static __inline__ float high_part(float x)
{
    return from_bits(float_bits(x) & ~0xfff);
}

float __ieee754_powf(float x, float y)
{
    int xbits = float_bits(x);
    int ybits = float_bits(y);
    int xmag = xbits & 0x7fffffff;
    int ymag = ybits & 0x7fffffff;
    int parity = 0;
    int zbits;
    int scale;
    float magnitude;
    float log_high, log_low;
    float product_high, product_low;
    float z, sign, high, low, square, correction;

    if (ymag == 0)
        return 1.0f;
    if (xmag > 0x7f800000 || ymag > 0x7f800000)
        return x + y;

    if (xbits < 0) {
        if (ymag >= 0x4b800000) {
            parity = 2;
        } else if (ymag >= 0x3f800000) {
            const int shift = 150 - (ymag >> 23);
            const int integer = ymag >> shift;
            if ((integer << shift) == ymag)
                parity = 2 - (integer & 1);
        }
    }
    if (ymag == 0x7f800000) {
        if (xmag == 0x3f800000)
            return y - y;
        if (xmag > 0x3f800000)
            return ybits < 0 ? 0.0f : y;
        return ybits < 0 ? -y : 0.0f;
    }
    if (ymag == 0x3f800000)
        return ybits < 0 ? 1.0f / x : x;
    if (ybits == 0x40000000)
        return x * x;
    if (ybits == 0x3f000000 && xbits >= 0)
        return __ieee754_sqrtf(x);

    magnitude = retail_fabsf(x);
    if (xmag == 0x7f800000 || xmag == 0 || xmag == 0x3f800000) {
        if (ybits < 0)
            magnitude = 1.0f / magnitude;
        if (xbits < 0) {
            if (xmag == 0x3f800000 && parity == 0) {
                float invalid = magnitude - magnitude;
                return invalid / invalid;
            }
            if (parity == 1)
                magnitude = -magnitude;
        }
        return magnitude;
    }
    if (xbits < 0 && parity == 0) {
        float invalid = x - x;
        return invalid / invalid;
    }

    if (ymag > 0x4d000000) {
        float delta;
        float series;
        if (xmag < 0x3f7ffff8 || xmag > 0x3f800007) {
            if (xmag < 0x3f7ffff8 ? ybits < 0 : ybits > 0)
                return D_01F2118C;
            return 0.0f;
        }
        delta = x - 1.0f;
        series = (delta * delta) *
            (0.5f - delta * (0.33333334327f - delta * 0.25f));
        high = delta * 1.4426879883f;
        low = delta * 7.0526075433e-06f - series * 1.4426950216f;
        log_high = high_part(high + low);
        log_low = low - (log_high - high);
    } else {
        int bin;
        int exponent = 0;
        int mantissa;
        float pivot, inverse, slope, slope_high, slope_low, sum_high;
        float t, r, slope_square, leading, trailing;

        if (xmag < 0x00800000) {
            magnitude *= 16777216.0f;
            exponent = -24;
            xmag = float_bits(magnitude);
        }
        exponent += (xmag >> 23) - 127;
        mantissa = xmag & 0x7fffff;
        xmag = mantissa | 0x3f800000;
        if (mantissa < 0x1cc472) {
            bin = 0;
        } else if (mantissa <= 0x5db3d6) {
            bin = 1;
        } else {
            bin = 0;
            xmag -= 0x00800000;
            ++exponent;
        }
        magnitude = from_bits(xmag);
        pivot = D_01F21108[bin];
        inverse = 1.0f / (magnitude + pivot);
        slope = (magnitude - pivot) * inverse;
        slope_high = high_part(slope);
        sum_high = from_bits(((xmag >> 1) | 0x20000000) + 0x40000 + (bin << 21));
        slope_low = inverse * (((magnitude - pivot) - slope_high * sum_high) -
            slope_high * (magnitude - (sum_high - pivot)));
        slope_square = slope * slope;
        r = (slope_square * slope_square) *
            (0.60000002384f + slope_square *
            (0.42857143283f + slope_square *
            (0.33333334327f + slope_square *
            (0.27272811532f + slope_square *
            (0.23066075146f + slope_square * 0.20697501302f)))));
        r += slope_low * (slope_high + slope);
        square = slope_high * slope_high;
        t = high_part(3.0f + square + r);
        r = slope_low * t + (r - ((t - 3.0f) - square)) * slope;
        high = high_part(slope_high * t + r);
        low = r - (high - slope_high * t);
        leading = high * 0.96179199219f;
        trailing = high * 4.7017383622e-06f + low * 0.96179670095f + D_01F21118[bin];
        log_high = high_part(leading + trailing + D_01F21110[bin] + (float)exponent);
        log_low = trailing - (((log_high - (float)exponent) - D_01F21110[bin]) - leading);
    }

    sign = xbits < 0 && parity == 1 ? -1.0f : 1.0f;
    high = high_part(y);
    product_low = (y - high) * log_high + y * log_low;
    product_high = high * log_high;
    z = product_low + product_high;
    zbits = float_bits(z);

    if (zbits > 0x43000000 ||
        (zbits == 0x43000000 && z - product_high < product_low + 4.2995665694e-08f))
        return (sign * 1.0e30f) * 1.0e30f;
    if (zbits != 0x43000000 &&
        ((zbits & 0x7fffffff) > 0x43160000 ||
        (zbits == (int)0xc3160000U && product_low <= z - product_high)))
        return (sign * 1.0e-30f) * 1.0e-30f;

    scale = 0;
    if ((zbits & 0x7fffffff) > 0x3f000000) {
        int exponent = ((zbits & 0x7fffffff) >> 23) - 126;
        int rounded = zbits + (0x00800000 >> exponent);
        exponent = ((rounded & 0x7fffffff) >> 23) - 127;
        product_high -= from_bits(rounded & ~(0x007fffff >> exponent));
        scale = ((rounded & 0x007fffff) | 0x00800000) >> (23 - exponent);
        if (zbits < 0)
            scale = -scale;
    }

    z = high_part(product_low + product_high);
    high = z * 0.69314575195f;
    low = (product_low - (z - product_high)) * 0.69314718246f + z * 1.4286065380e-06f;
    z = high + low;
    correction = low - (z - high);
    square = z * z;
    high = z - square *
        (0.16666667163f + square *
        (-0.0027777778450f + square *
        (6.6137559770e-05f + square * (-1.6533901999e-06f + square * 4.1381369442e-08f))));
    low = (z * high) / (high - 2.0f) - (correction + z * correction);
    z = 1.0f - (low - z);
    zbits = float_bits(z) + scale * 0x00800000;
    if ((zbits >> 23) <= 0)
        z = scalbnf(z, scale);
    else
        z = from_bits(zbits);
    return sign * z;
}
