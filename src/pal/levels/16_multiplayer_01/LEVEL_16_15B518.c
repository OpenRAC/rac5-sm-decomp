/* RAC5 role
 * Symbol: func_15B518
 * Name: ActivateMootator
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: medium
 * Behavior: Activation handler of the Mootator object. It clears the
 *   0x1A8-byte state, copies a default vector to the current and previous
 *   positions and a transformed sample point to the reference, writes the
 *   fixed tuning values and picks one of two values depending on whether
 *   func_022C28 returns 2 or more for item 13. It installs func_15BE60 as the
 *   callback of the hooks record, starts the effect and the sound, sets an
 *   object flag and returns 1.
 * Evidence: The class table of this module lists the body as
 *   Mootator::activate. Item number 13 and the player's column are passed to
 *   func_022C28 and func_0211E8, and func_05D910 receives two samples with
 *   volume-like values 0.6, 0.4 and 10. The meaning of most tuning fields is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x15C830
 */

/* LEVEL_16.REL:0x15C830 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float v[4];
} Sample;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x10];
    Vec3 current;
    char pad1C[4];
    Vec3 previous;
    float timer;
    Vec3 reference;
    int field3C;
    char pad40[0x4E - 0x40];
    unsigned char modelIndex;
    char pad4F;
    float field50;
    float field54;
    int field58;
    int field5C;
    float field60;
    int field64;
    int field68;
    int field6C;
    int field70;
    float field74;
    float field78;
    int field7C;
    int field80;
    unsigned int field84;
    int field88;
    float field8C;
    float field90;
    int field94;
    float field98;
    float field9C;
    float fieldA0;
    int fieldA4;
    char effect[0x188 - 0xA8];
    int field188;
    char pad18C[4];
    char field190[0x18];
} MootatorState;

typedef struct Mootator Mootator;

typedef struct {
    char pad00[0xDC];
    void (*callback)(Mootator *);
} MootatorHooks;

struct Mootator {
    Matrix transform;
    char pad40[4];
    unsigned char modelIndex;
    unsigned char mode;
    char pad46[2];
    MootatorHooks *hooks;
    char pad4C[0x58 - 0x4C];
    MootatorState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x74 - 0x68];
    unsigned short typeFlags;
};

typedef struct {
    char pad00[0xF8];
    int column;
} Player;

typedef struct {
    float f[2];
    int n;
} SoundSample;

extern Player *D_001A2114[1];
extern const float D_001CCD18[4];
extern Sample D_001D5688;
extern SoundSample D_001D56E0;
extern const unsigned int D_001D5620[2];
extern const unsigned char D_001C42B8[];

extern void *memset(void *out, int value, unsigned int size);
extern void func_104778(Sample *out, Matrix *transform, Sample *sample);
extern void func_069158(void *effect, int kind, int a, int b, const void *params);
extern int func_022C28(unsigned int index, int column);
extern void func_15CDF0(char *record);
extern void func_15BE60(Mootator *object);
extern void func_0211E8(void *flags, int kind, int column, int option);
extern void func_05D910(Player *player, SoundSample *first, SoundSample *second,
                        int mode, float x, float y, float z);

static inline void Copy3(Vec3 *out, const float *values)
{
    out->x = values[0];
    out->y = values[1];
    out->z = values[2];
}

static inline int Upgraded(int column)
{
    return func_022C28(13, column) >= 2;
}

int func_15B518(Mootator *object)
{
    MootatorState *state = object->state;
    Sample point;
    const float half = 0.5f;
    const float four = 4.0f;

    memset(state, 0, sizeof(*state));
    Copy3(&state->current, D_001CCD18);
    Copy3(&state->previous, D_001CCD18);
    func_104778(&point, &object->transform, &D_001D5688);
    Copy3(&state->reference, point.v);
    func_069158(state->effect, 0, 0x44, 0x45, D_001C42B8);
    state->timer = -1.0f;
    state->modelIndex = object->modelIndex;
    state->field80 = 2;
    state->field50 = 0.2f;
    state->field54 = 0.65f;
    state->field60 = (0.10000001f * STEP);
    state->field68 = 0x7800;
    state->field70 = 12;
    state->field74 = four;
    state->field78 = half;
    state->field5C = 4;
    state->field188 = 0;
    state->field3C = 0;
    state->field58 = 0;
    state->field7C = 0;
    state->field64 = 0;
    state->field6C = 0;
    state->field84 = D_001D5620[Upgraded(D_001A2114[0]->column)];
    state->field8C = four;
    state->field9C = four;
    state->field90 = half;
    state->fieldA0 = half;
    state->field98 = half;
    state->field94 = 0;
    state->field88 = 0;
    state->fieldA4 = 0;
    object->hooks->callback = func_15BE60;
    object->mode = 0;
    func_15CDF0(state->field190);
    func_0211E8(&object->typeFlags, 13, D_001A2114[0]->column, -1);
    func_05D910(D_001A2114[0], &D_001D56E0,
                (SoundSample *)&D_001D5688, 1, 0.6f, 0.4f, 10.0f);
    object->flags |= 0x40000;
    return 1;
}
