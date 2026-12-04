/* LEVEL_18.REL:0x084AF8, 320-byte body.
 * Registers records with any component outside the retail limit, capped at 64 records.
 * pinned links 296 bytes with 76 differing words,
 * beginning at +0x4.
 * Qualify the three compiler-emitted soft-double names and the Ps2EeAs constant expansion. The boot source uses ordinary double operators.
 */
struct Record;
extern unsigned int D_001A587C;
extern struct Record *D_0024E940[64];
extern double func_198280(float);
extern double func_197820(double, double);
extern int func_197DB0(double, double);

static __inline__ int outside_limit(float value)
{
    double magnitude = func_198280(value);

    if (func_197DB0(magnitude, 0.0) < 0)
        magnitude = func_197820(0.0, magnitude);
    return func_197DB0(magnitude, 9.999999747378752e-06) > 0;
}

void func_084AF8(struct Record *record)
{
    char *data = (char *)record;
    unsigned int count = *(unsigned int *)(data + 0x6c);
    unsigned int index;
    const float *component = (const float *)(data + 0x9c);
    int outside = 0;

    index = 0;
    if (count != 0) {
        do {
            if (outside_limit(component[0]) || outside_limit(component[1]))
                outside = 1;
            component = (const float *)((const char *)component + 0x3c);
        } while (++index < count);
    }

    if (outside && D_001A587C < 64)
        D_0024E940[D_001A587C++] = record;
}
