/* USA LEVEL_17.REL:0x085BF0, 320-byte material update registration.
 * Pinned GNU EE and Ps2EeAs link 312 bytes with 75 different words
 * from +0x8. The SN assembler expands the double constant inline.
 * Reopen after qualifying the compiler-emitted soft-float bindings
 * or recovering the original loop and helper value lifetimes.
 */
/* Uses the same register-width soft-float entry points as the retail material scan. */
typedef struct {
    float first;
    float second;
    char pad08[0x34];
} MatEntry;

typedef struct {
    char pad00[0x6c];
    unsigned int count;
    char pad70[0x2c];
    MatEntry entries[1];
} Material_PS2;

extern unsigned int D_001979FC;
extern Material_PS2 *D_0023F8C0[64];

extern double func_18A428(float);
extern int func_189F58(double, double);
extern double func_1899C8(double, double);

void func_085BF0(Material_PS2 *material)
{
    int found = 0;
    unsigned int i;
    unsigned int count = material->count;

    for (i = 0; i < count; ++i) {
        double value = func_18A428(material->entries[i].first);
        if (func_189F58(value, 0.0) < 0)
            value = func_1899C8(0.0, value);
        if (func_189F58(value, 1e-5f) <= 0) {
            value = func_18A428(material->entries[i].second);
            if (func_189F58(value, 0.0) < 0)
                value = func_1899C8(0.0, value);
            if (func_189F58(value, 1e-5f) <= 0)
                continue;
        }
        found = 1;
    }
    if (found && D_001979FC < 64)
        D_0023F8C0[D_001979FC++] = material;
}
