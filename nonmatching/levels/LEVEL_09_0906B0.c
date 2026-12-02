/* LEVEL_09.REL 0x0906B0..0x0907F0 (exclusive).
 * 320 bytes exact in an isolated link with private local bindings.
 * The strict resolver needs the three compiler-emitted soft-float helper bindings.
 */
/* Adapted from the retained USA boot MATERIAL_RegisterForUpdate reconstruction. */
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

extern unsigned int D_001E01CC;
extern Material_PS2 *D_0027F8C0[64];

void func_0906B0(Material_PS2 *m) {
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
    if (found && D_001E01CC < 64) D_0027F8C0[D_001E01CC++] = m;
}
