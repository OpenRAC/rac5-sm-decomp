/* USA LEVEL_16.REL:0x0851B0.
 * Pinned compiler and Ps2EeAs, 320/320 bytes in a diagnostic link.
 * Exact 320-byte diagnostic link through PS2 SN with the original soft-
 * float local addresses. The public resolver needs a checked local binding
 * for fptodp, dpcmp and dpsub.
 */
/* Adapted from the retained boot MATERIAL_RegisterForUpdate source. */
typedef struct {
    float a;
    float b;
    char pad[0x34];
} MatEntry;
typedef struct {
    char pad0[0x6C];
    unsigned int count;
    char pad1[0x2C];
    MatEntry e[1];
} Material_PS2;

extern unsigned int D_001A43FC;
extern Material_PS2 *D_0024E5C0[64];

void func_0851B0(Material_PS2 *m) {
    int found = 0;
    unsigned int i;
    for (i = 0; i < m->count; i++) {
        double v = m->e[i].a;
        if (v < 0) v = -v;
        if (!(v > 1e-5f)) {
            v = m->e[i].b;
            if (v < 0) v = -v;
            if (!(v > 1e-5f)) continue;
        }
        found = 1;
    }
    if (found && D_001A43FC < 64) D_0024E5C0[D_001A43FC++] = m;
}
