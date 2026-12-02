/*
 * Isolated SN link, sdk991111 (-O2 -G0). 492 bytes for a 472-byte body.
 * 115 differing words, first at +0x0.
 * Confirm the formatter callback typedef and the positive exponent-loop
 * live range.
 */
/* USA boot: write a signed decimal mantissa and its adjusted exponent. */
typedef void (*FormatOutput)(void *, int *, int);
typedef union {
    double number;
    unsigned long long bits;
} DoubleRepresentation;

extern int dpcmp(double, double);
extern double dpsub(double, double);
extern double dpmul(double, double);
extern double dpdiv(double, double);
extern long long __fixunsdfdi(double);
extern int func_01ED2340(double);
extern int func_01ED3310(FormatOutput, void *, int *, const char *, ...);
extern const char D_01F275A0[], D_01F275A8[], D_01F275B0[];
extern const double D_01F275B8, D_01F275C0, D_01F275C8;

int func_01ED23D0(FormatOutput output, void *context, int *remaining, double number)
{
    int exponent = 0;
    int written = 0;
    DoubleRepresentation mantissa;

    if (*remaining == 0)
        return 0;
    if (dpcmp(number, 0.0) < 0) {
        number = dpsub(0.0, number);
        written = 1;
        output(context, remaining, '-');
        --*remaining;
    }
    if (dpcmp(number, D_01F275B8) < 0) {
        while (dpcmp(number, D_01F275C0) < 0) {
            --exponent;
            number = dpmul(number, 10.0);
        }
    } else if (dpcmp(number, 1.0) >= 0) {
        while (dpcmp(number, 1.0) >= 0) {
            ++exponent;
            number = dpdiv(number, 10.0);
        }
    }

    /* The second helper consumes the first helper's result as raw bits. */
    mantissa.bits = __fixunsdfdi(dpmul(number, D_01F275C8));
    written += func_01ED3310(output, context, remaining, D_01F275A0,
                            func_01ED2340(mantissa.number));
    written += func_01ED3310(output, context, remaining,
                            exponent < 0 ? D_01F275B0 : D_01F275A8, exponent);
    return written;
}
