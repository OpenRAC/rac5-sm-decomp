/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:117BA8 408/428 B, 104 different words, first +0x0.
 * LEVEL_23.REL:140F00 408/428 B, 105 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Check table slot/phase evaluation and resolve both named memset site positions at both placements.
 */

typedef struct {
    char pad00[0x30];
    unsigned int itemCount;
} InitData;

typedef struct {
    char pad00[0x200];
    unsigned int counter;
    unsigned int material0, material1;
    int effect;
    int surface0, surface1;
    unsigned int material2, material3;
    unsigned int phase[7];
} SurfaceGlobals;

extern SurfaceGlobals D_002E79B0;
extern unsigned int D_001ED980[];
extern int *D_00166490, *D_0016648C;
extern char D_00178DF0[];
extern int func_100C58(unsigned int);
extern void func_1187D8(int *, unsigned int);
extern unsigned int func_14A630(float);
extern void *func_0EB508(int, int, char *, int);
extern void *memset(void *, int, unsigned int);

void func_117BA8(InitData *init)
{
    SurfaceGlobals *surface = &D_002E79B0;
    unsigned char i = 0;

    surface->counter = 0;
    surface->material0 = (D_001ED980[0x86] << 16) | 0x50002059u;
    surface->material1 = (D_001ED980[7] << 16) | 0x500004D9u;
    surface->effect = func_100C58(0x2629B934u);
    surface->material2 = (D_001ED980[0x1A] << 16) | 0x50003459u;
    surface->material3 = surface->material2;
    func_1187D8(&surface->surface0, surface->material2);
    func_1187D8(&surface->surface1, surface->material3);
    do {
        surface->phase[i] = func_14A630((float)i * 32768.0f / 6.0f);
        ++i;
    } while (i < 6);
    surface->phase[6] = 0x8000;
    D_00166490 = func_0EB508(init->itemCount * 4, 0, D_00178DF0, 0x264);
    memset(D_00166490, 0, init->itemCount * 4);
    D_0016648C = func_0EB508(init->itemCount * 4, 0, D_00178DF0, 0x266);
    memset(D_0016648C, 0, init->itemCount * 4);
}
