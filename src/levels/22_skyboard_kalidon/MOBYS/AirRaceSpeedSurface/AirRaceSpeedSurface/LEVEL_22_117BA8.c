/* RAC5 role
 * Symbol: func_117BA8
 * Name: InitSpeedSurfaceClass
 * Kind: descriptive
 * Subsystem: Air race / Speed surface
 * Confidence: medium
 * Behavior: Sets up the shared state of the class once per level: clears an
 *   activity word, packs three words from the table D_001ED980 with fixed bit
 *   patterns, resolves a sound by hash and derives two draw words with
 *   func_1187D8. It fills six evenly spaced angles over half a turn (32768
 *   units), stores 0x8000, and allocates two arrays of four bytes per
 *   instance, which it clears.
 * Evidence: The body is the level_setup slot of AirRaceSpeedSurface.
 *   func_0EB508 allocates with a file name and line, func_100C58 resolves a
 *   sound definition from a hash, and the instance count is read at +0x30 of
 *   the argument. The meaning of the packed words is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x117BA8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x117BA8 */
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

extern unsigned int D_001ED980[];
extern SpeedSurfaceGlobals D_002E79B0;
extern int *D_00166490[1];
extern int *D_0016648C[1];
extern char D_00178DF0[];

extern unsigned int func_14A630(float value);
extern void *memset(void *p, int c, unsigned int n);
extern void *func_100C58(unsigned int signature);
extern void func_1187D8(int *out, unsigned int word);
extern void *func_0EB508(int size, int zero, char *file, int line);

void func_117BA8(ClassInfo *info)
{
    unsigned char i;

    D_002E79B0.active = 0;
    D_002E79B0.tint_a = (D_001ED980[0x86] << 16) | 0x50002059;
    D_002E79B0.tint_b = (D_001ED980[0x07] << 16) | 0x500004D9;
    D_002E79B0.sound = (int)func_100C58(0x2629B934);
    D_002E79B0.state_b = D_002E79B0.state_a = (D_001ED980[0x1A] << 16) | 0x50003459;
    func_1187D8(&D_002E79B0.draw_a, D_002E79B0.state_a);
    func_1187D8(&D_002E79B0.draw_b, D_002E79B0.state_b);
    for (i = 0; i < 6; i++) {
        unsigned int *angle = &D_002E79B0.angles[i];

        *angle = func_14A630((float)i * 32768.0f / 6.0f);
    }
    D_002E79B0.half_turn = 0x8000;
    D_00166490[0] = func_0EB508(info->count * 4, 0, D_00178DF0, 0x264);
    memset(D_00166490[0], 0, info->count * 4);
    D_0016648C[0] = func_0EB508(info->count * 4, 0, D_00178DF0, 0x266);
    memset(D_0016648C[0], 0, info->count * 4);
}
