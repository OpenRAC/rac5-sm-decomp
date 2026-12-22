/* RAC5 role
 * Symbol: func_1B2B20
 * Name: StartBossFight
 * Kind: descriptive
 * Subsystem: Bosses / Level 08
 * Confidence: medium
 * Behavior: Starts the boss: puts it at a random angle on its circle around
 *   the arena centre, clears its motion values, enters its collision proxy in
 *   the world grid and turns it to face the player. It then poses the model,
 *   sets the camera limits, starts the movie slot with its completion
 *   callbacks, creates the seven helper objects once with their looping sound,
 *   starts the boss sound and enters the state picked by the state selector.
 * Evidence: The circle around D_0026F558 and the fields at 0x3A4 to 0x3C0
 *   are those used by the boss movement LEVEL_08:0x1B38D0; func_027038 plays a
 *   movie, func_0844E0 creates the helpers by model hash, func_1B00D8 picks
 *   the state and func_1B22A0 enters it. The original boss name is not in this
 *   code.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B2B20; one complete USA placement
 */

/* LEVEL_08.REL:0x1B2B20 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Model;

typedef struct {
    char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct Voice Voice;
typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Actor *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad018[0x1C4];
    Actor *helpers[7];
    char pad1F8[0x1A4];
    Voice *voice;
    Voice *helperVoice;
    float side;
    float lean;
    float radius;
    float angle;
    float f3B4;
    float drift;
    float spin;
    float turn;
    float volume;
    unsigned char phase;
    unsigned char b3C9;
    unsigned char hasHelpers;
} State;

typedef struct {
    char pad00[0x10];
    char *record;
    Actor *partner;
} Params;

struct Actor {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int pad78 : 16;
    unsigned int layer : 4;
    unsigned int pad7A : 12;
};

typedef struct {
    char pad00[0x68];
} Grid;

typedef void (*MovieCompletion)(void *context);

extern ModelTable *D_0024FC50;
extern int D_00251BDC;
extern const Vec3 D_00261B08;
extern const Vec3 D_0026F558;
extern Grid D_0027E978[];
extern Matrix D_002843D0;
extern Sound *D_003E7BA0[7];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0038E8(float *vector, float value, int a, int b);
extern void func_0039A0(int a, float value, int b);
extern void func_0039C8(int a, float value, int b);
extern void func_0039F8(int a, float value, int b);
extern void func_003A20(int a, float value, int b);
extern void func_027038(int slot, int index, MovieCompletion completion, MovieCompletion secondary, void *context, int a, int b);
extern Actor *func_0844E0(Model *model, unsigned int variant, Matrix *matrix, int alpha);
extern void func_084AC8(Actor *actor, float time, unsigned int index);
extern void func_088940(Actor *actor, int sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern int func_089D30(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_09D490(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_178460(char *record, unsigned char value);
extern int func_1B00D8(Actor *actor);
extern void func_1B22A0(Actor *actor, int mode, int next);
extern void func_1B4228(void *context);
extern void func_1B4290(void *context);

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void PlaceOnCircle(Actor *actor)
{
    State *state = actor->state;
    float angle = state->angle;
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    actor->matrix.position.x = D_0026F558.x + state->radius * c;
    actor->matrix.position.z = D_0026F558.z + state->radius * s;
}

static __inline__ void ResetMotion(Actor *actor)
{
    State *state = actor->state;

    state->side = 0.0f;
    state->lean = 0.0f;
    state->f3B4 = 0.0f;
    state->spin = 0.0f;
    state->turn = 0.0f;
    state->drift = 0.0f;
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void AddProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, proxy->owner)) {
        int grid = IsLarge(&low, &high);

        proxy->grid = grid;
        func_09D490(&D_0027E978[grid], proxy, &low, &high, flags);
    }
}

static __inline__ void DirectionFlat(Vec4 *out, const Matrix *from, const Matrix *to)
{
    out->x = to->position.x - from->position.x;
    out->z = to->position.z - from->position.z;
}

static __inline__ void NormalizeFlat(Vec4 *v)
{
    float length = Sqrt(v->x * v->x + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void TurnRight(Vec4 *out, const Vec4 *in)
{
    out->x = in->z;
    out->y = 0.0f;
    out->z = -in->x;
}

static __inline__ Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->models[i].hash == hash)
            return &D_0024FC50->models[i];
    }
    return 0;
}

static __inline__ Actor *Create(unsigned int hash, Matrix *matrix, int alpha)
{
    Model *model = FindModel(hash);

    if (model == 0)
        return 0;
    return func_0844E0(model, hash, matrix, alpha);
}

static __inline__ void Play(Actor *actor, Sound *sound, Voice **handle)
{
    if (sound != 0)
        func_088940(actor, (int)sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

static __inline__ void CreateHelpers(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;

    if (!state->hasHelpers) {
        for (i = 0; i < 7; i++)
            state->helpers[i] = Create(0x75CAA72C, 0, 0xFF);
        state->hasHelpers = 1;
        Play(actor, D_003E7BA0[6], &state->helperVoice);
    }
}

void func_1B2B20(Actor *actor)
{
    Params *params = actor->params;
    State *state = actor->state;
    float angle;
    int next;

    func_178460(params->record, 1);
    params->partner->flags |= 0x200000;
    angle = RandomRange(-3.1415927f, 6.2831855f);
    state->radius = 13.0f;
    state->angle = angle;
    actor->matrix.position.y = D_0026F558.y + 3.0f;
    PlaceOnCircle(actor);
    ResetMotion(actor);
    AddProxy(&state->proxy, 0x1191);
    actor->matrix.forward.y = 0.0f;
    DirectionFlat(&actor->matrix.forward, &actor->matrix, &D_002843D0);
    NormalizeFlat(&actor->matrix.forward);
    Copy(&actor->matrix.up, &D_00261B08);
    TurnRight(&actor->matrix.right, &actor->matrix.forward);
    state->phase = 2;
    func_084AC8(actor, 0.0f, 2);
    actor->layer = 2;
    func_0039A0(100, 1.0f, 3);
    func_0039C8(100, 1.0f, 3);
    func_0039F8(100, 1.0f, 3);
    func_003A20(100, 1.0f, 3);
    func_0038E8(&actor->matrix.forward.x, 1.0f, 0, 3);
    func_027038(2, 0, func_1B4290, func_1B4228, actor, D_00251BDC, 1);
    CreateHelpers(actor);
    Play(actor, D_003E7BA0[0], &state->voice);
    next = func_1B00D8(actor);
    func_1B22A0(actor, actor->mode, next);
}
