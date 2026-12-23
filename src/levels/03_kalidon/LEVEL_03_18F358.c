/* RAC5 role
 * Symbol: func_18F358
 * Name: UpdateMagneticRoom
 * Kind: descriptive
 * Subsystem: Level objects / Magnetic room
 * Confidence: high
 * Behavior: Update of the magnetic room object. It becomes active when the
 *   player reaches one of two doorways and inactive when he leaves its area.
 *   While active it can show a help text, creates sparks, and during player
 *   state 0x2B it starts four lightning beams from the player every 2 to 4
 *   seconds and updates them until they end.
 * Evidence: The class name in the module is Lvl3MagnaRoom, and the layout
 *   text after D_0023D500 names the fields deathTrigger, doorway1, doorway2
 *   and updateArea. func_18F738 picks the beam's end point, func_06C860 starts
 *   a beam and func_06CD88 ends it. What player state 0x2B and the byte set on
 *   the death trigger mean is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18F358; one complete USA placement
 */

/* LEVEL_03.REL:0x18F358 */
#define MESSAGE_SLOT (-120)
#define SHOW_MESSAGE(text, slot) do { func_0B3A20(text, slot, 0xFFFFFFFF); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 16 bytes shorter */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    signed char state;
} Beam;

typedef struct {
    char pad_00[0x46];
    unsigned char marked;
} Trigger;

typedef struct {
    Trigger *death_trigger;
    void *doorway1;
    void *doorway2;
    void *update_area;
} Setup;

typedef struct {
    Beam *beams[4];
    Vec3 target;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char phase;
    char pad_46[0xE];
    Setup *setup;
    State *state;
    char pad_5C[0x14];
    float timer;
} Moby;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0xC4];
    short state;
} Hero;

typedef struct {
    char data[0x44];
} BeamConfig;

typedef struct {
    char data[0x2C];
} BurstSettings;

typedef struct {
    Vec3 position;
    float distance_min;
    float distance_max;
    Vec3 axis;
    float cosine_min;
    const BurstSettings *settings;
} Burst;

typedef struct Sound Sound;

extern unsigned int D_0020C638;
extern BeamConfig D_00221328;
extern int D_0022136C;
extern unsigned int D_00221370;
extern float D_00221374;
extern Vec3 D_00230D88;
extern char D_0023D500[];
extern BurstSettings D_0023D5A0;
extern Hero D_0024FFC0;
extern Sound *D_003B1BE8;

extern int rand(void);
extern void SND_PlayPositionalSound(Sound *sound, const Vec3 *position, float volume, void **out, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern Vec3 *func_01A0E0(void);
extern int func_084588(const void *volume, const Vec3 *point);
extern int func_0B3348(int index);
extern int func_0B3A20(char *line, int index, unsigned int flags);
extern int func_0B3A50(int index);
extern Beam *func_06C810(void);
extern void func_06C850(Beam *beam);
extern void func_06C860(Beam *beam, BeamConfig *config, Vec3 *from, Vec3 *to, Vec3 *up);
extern void func_06C910(Beam *beam);
extern void func_06CD88(Beam *beam);
extern void func_18F738(Moby *moby, Vec3 *out, int probe, Vec3 *normal);
extern void func_0FBA00(int emitter, Burst *burst, int count, float age, float age_step);
extern void func_09B0D8(Vec3 *position, unsigned int texture, float width, float height, int color, int bias);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ unsigned char IsFinished(const Beam *beam)
{
    return beam->state == 3;
}

static __inline__ Hero *GetHero(void)
{
    return &D_0024FFC0;
}

void func_18F358(Moby *moby)
{
    Setup *setup = moby->setup;
    State *state = moby->state;
    Vec3 position;
    Burst burst;
    unsigned int i;
    unsigned int j;

    Copy(&position, func_01A0E0());
    if (moby->phase == 0) {
        setup->death_trigger->marked = 1;
        if (func_084588(setup->doorway1, &position) || func_084588(setup->doorway2, &position))
            moby->phase = 1;
    } else if (moby->phase == 1) {
        if (!func_084588(setup->update_area, &position)) {
            moby->phase = 0;
            setup->death_trigger->marked = 1;
            return;
        }
        if (func_084588(setup->doorway1, &position) || func_084588(setup->doorway2, &position))
            setup->death_trigger->marked = 1;
        D_00221374 += 0.033333335f;
        if (D_00221374 > 1800.0f) {
            if (!func_0B3348(MESSAGE_SLOT)) {
                SHOW_MESSAGE(D_0023D500, MESSAGE_SLOT);
                func_0B3A50(MESSAGE_SLOT);
                D_00221374 = 0.0f;
            } else {
                func_0B3A50(MESSAGE_SLOT);
                SHOW_MESSAGE(D_0023D500, MESSAGE_SLOT);
                D_00221374 = 0.0f;
            }
        } else if (D_00221374 > 600.0f) {
            if (!func_0B3348(MESSAGE_SLOT))
                SHOW_MESSAGE(D_0023D500, MESSAGE_SLOT);
        }
        moby->timer -= 0.033333335f;
        if (GetHero()->state == 0x2B && moby->timer <= 0.0f) {
            moby->timer = RandomFloat(2.0f, 4.0f);
            func_18F738(moby, &state->target, 1, 0);
            for (j = 0; j < 4; j++) {
                state->beams[j] = func_06C810();
                if (state->beams[j] != 0) {
                    func_06C860(state->beams[j], &D_00221328, &GetHero()->position, &moby->position, &D_00230D88);
                    if (D_003B1BE8 != 0)
                        SND_PlayPositionalSound(D_003B1BE8, &state->target, 0.0f, 0, D_0020C638);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            Beam *beam = state->beams[i];

            if (beam != 0) {
                func_06C910(beam);
                if (IsFinished(beam)) {
                    func_06CD88(beam);
                    func_06C850(beam);
                    state->beams[i] = 0;
                }
            }
        }
        burst.settings = &D_0023D5A0;
        func_18F738(moby, &burst.position, 1, &burst.axis);
        burst.distance_min = 0.0f;
        burst.distance_max = 0.1f;
        burst.cosine_min = 0.1f;
        func_0FBA00(D_0022136C, &burst, 5, 0.0f, 0.0f);
        func_09B0D8(&burst.position, D_00221370, 0.2f, 0.2f, 0x995AF5F5, -100);
    }
}
