/* USA LEVEL_01.REL:0x093F58, 320-byte body.
 * Isolated pinned / ps2eeas, -O2 -G0.
 * 320 of 320 bytes exact with an isolated reviewed alias link. The strict
 * resolver leaves the three soft-float runtime names unresolved.
 * Reopen: Qualify the local fptodp, dpcmp and dpsub bindings and verify
 * them at every material-update placement.
 */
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

extern unsigned int D_001F63CC;
extern Material_PS2 *D_00298140[64];

void func_093F58(Material_PS2 *m) {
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
    if (found && D_001F63CC < 64) D_00298140[D_001F63CC++] = m;
}
