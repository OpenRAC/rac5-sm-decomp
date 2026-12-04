/* Explicit soft-float calls permit a strict isolated link with Ps2EeAs.
 * It links 312 of 320 bytes with 76 differing words starting at +0x0.
 * The compiler-generated calls in the primary form preserve the retail
 * scheduling. Use this form to compare the placement-local helper ABI.
 */
/* Registers a material if either member of a float pair exceeds the update threshold. */
typedef struct {
    float a;
    float b;
    char pad[0x34];
} MatEntry;

typedef struct {
    char pad0[0x6c];
    unsigned int count;
    char pad1[0x2c];
    MatEntry entries[1];
} Material;

extern unsigned int D_0014B04C;
extern Material *D_001B0180[64];
extern double func_140038(float);
extern int func_13FB68(double, double);
extern double func_13F5D8(double, double);

void func_077E18(Material *material)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < material->count; i++) {
        double value = func_140038(material->entries[i].a);
        if (func_13FB68(value, 0.0) < 0)
            value = func_13F5D8(0.0, value);
        if (func_13FB68(value, (double)1e-5f) <= 0) {
            value = func_140038(material->entries[i].b);
            if (func_13FB68(value, 0.0) < 0)
                value = func_13F5D8(0.0, value);
            if (func_13FB68(value, (double)1e-5f) <= 0)
                continue;
        }
        found = 1;
    }
    if (found && D_0014B04C < 64)
        D_001B0180[D_0014B04C++] = material;
}
