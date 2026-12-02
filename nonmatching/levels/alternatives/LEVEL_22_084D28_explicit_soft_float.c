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

extern unsigned int D_0015574C;
extern Material *D_001EDD00[64];
extern double func_14A6F8(float);
extern int func_14A228(double, double);
extern double func_149C98(double, double);

void func_084D28(Material *material)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < material->count; i++) {
        double value = func_14A6F8(material->entries[i].a);
        if (func_14A228(value, 0.0) < 0)
            value = func_149C98(0.0, value);
        if (func_14A228(value, (double)1e-5f) <= 0) {
            value = func_14A6F8(material->entries[i].b);
            if (func_14A228(value, 0.0) < 0)
                value = func_149C98(0.0, value);
            if (func_14A228(value, (double)1e-5f) <= 0)
                continue;
        }
        found = 1;
    }
    if (found && D_0015574C < 64)
        D_001EDD00[D_0015574C++] = material;
}
