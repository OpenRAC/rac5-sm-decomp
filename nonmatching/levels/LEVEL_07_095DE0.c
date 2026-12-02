/* USA LEVEL_07.REL at 0x095DE0, pinned / ps2eeas.
 * Linked 320/320 bytes. Exact in a supplemental link with verified local soft-float targets.
 * Qualify the module-local soft-float targets in the strict linker before crediting this placement.
 */

typedef struct {
    float first;
    float second;
    char pad08[0x3C - 8];
} Record;

typedef struct {
    char pad00[0x6C];
    unsigned int count;
    char pad70[0x9C - 0x70];
    Record records[0];
} Material_PS2;

extern unsigned int D_0020A6CC;
extern void *D_002ADA40[64];

void func_095DE0(Material_PS2 *m)
{
    int found = 0;
    unsigned int i;
    for (i = 0; i < m->count; i++) {
        double v = m->records[i].first;
        if (v < 0) v = -v;
        if (!(v > 1e-5f)) {
            v = m->records[i].second;
            if (v < 0) v = -v;
            if (!(v > 1e-5f)) continue;
        }
        found = 1;
    }
    if (found && D_0020A6CC < 64) D_002ADA40[D_0020A6CC++] = m;
}
