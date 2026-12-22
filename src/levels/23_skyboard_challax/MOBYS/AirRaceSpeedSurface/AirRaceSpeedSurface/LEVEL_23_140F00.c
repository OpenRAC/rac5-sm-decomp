/* RAC5 role
 * Symbol: func_140F00
 * Name: InitSpeedSurfaceClass
 * Kind: descriptive
 * Subsystem: Air race / Speed surface
 * Confidence: medium
 * Behavior: Sets up the shared state of the class once per level: clears an
 *   activity word, packs three words from the table D_00269200 with fixed bit
 *   patterns, resolves a sound by hash and derives two draw words with
 *   func_141B30. It fills six evenly spaced angles over half a turn (32768
 *   units), stores 0x8000, and allocates two arrays of four bytes per
 *   instance, which it clears.
 * Evidence: The body is the level_setup slot of AirRaceSpeedSurface.
 *   func_101FC8 allocates with a file name and line, func_11AEE0 resolves a
 *   sound definition from a hash, and the instance count is read at +0x30 of
 *   the argument. The meaning of the packed words is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x140F00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x140F00 */
typedef struct {
    char pad_000[0x200];
    int active;
    unsigned int tint_a;
    unsigned int tint_b;
    int sound;
    int draw_a;
    int draw_b;
    unsigned int state_a;
    unsigned int state_b;
    unsigned int angles[6];
    int half_turn;
} SpeedSurfaceGlobals;

typedef struct {
    char pad_00[0x30];
    int count;
} ClassInfo;

extern unsigned int D_00269200[];
extern SpeedSurfaceGlobals D_00363708;
extern int *D_001DA990[1];
extern int *D_001DA98C[1];
extern char D_001EFDF8[];

extern unsigned int func_1BE6B8(float value);
extern void *memset(void *p, int c, unsigned int n);
extern void *func_11AEE0(unsigned int signature);
extern void func_141B30(int *out, unsigned int word);
extern void *func_101FC8(int size, int zero, char *file, int line);

void func_140F00(ClassInfo *info)
{
    unsigned char i;

    D_00363708.active = 0;
    D_00363708.tint_a = (D_00269200[0x86] << 16) | 0x50002059;
    D_00363708.tint_b = (D_00269200[0x07] << 16) | 0x500004D9;
    D_00363708.sound = (int)func_11AEE0(0x2629B934);
    D_00363708.state_b = D_00363708.state_a = (D_00269200[0x1A] << 16) | 0x50003459;
    func_141B30(&D_00363708.draw_a, D_00363708.state_a);
    func_141B30(&D_00363708.draw_b, D_00363708.state_b);
    for (i = 0; i < 6; i++) {
        unsigned int *angle = &D_00363708.angles[i];

        *angle = func_1BE6B8((float)i * 32768.0f / 6.0f);
    }
    D_00363708.half_turn = 0x8000;
    D_001DA990[0] = func_101FC8(info->count * 4, 0, D_001EFDF8, 0x264);
    memset(D_001DA990[0], 0, info->count * 4);
    D_001DA98C[0] = func_101FC8(info->count * 4, 0, D_001EFDF8, 0x266);
    memset(D_001DA98C[0], 0, info->count * 4);
}
