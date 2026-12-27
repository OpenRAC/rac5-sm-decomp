/* RAC5 role
 * Symbol: func_1ABA50
 * Name: RatchetShipAnimation_activate
 * Kind: descriptive
 * Subsystem: Level objects / Ship
 * Confidence: high
 * Behavior: Prepares the landed ship of a level. It clears the state record,
 *   turns the stored offsets of the data record into pointers, moves the ship
 *   actor down to the ground, saves its matrix, hides its color and loads
 *   three sounds. When D_0020F62C is set, the level number decides from the
 *   levels already reached and the previous level whether the state starts at
 *   1; in that state one input flag is disabled. It returns 0 and removes the
 *   object when a needed link is missing, and 1 otherwise.
 * Evidence: The function is the activate slot of the class
 *   RatchetShipAnimation. D_002201B4 is the base of the level links,
 *   func_020458 measures the distance to the ground, func_07FAE8 removes an
 *   object, func_1364E8 looks up a sound and func_027310 reads a flag of the
 *   progress record by level number. The meaning of state 1 beyond its use as
 *   a start state is inferred.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1ACEC8
 */

/* LEVEL_04.REL:0x1ACEC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
} Matrix;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0xDC];
    void (*callback)(struct Actor *actor);
} Model;

struct Actor {
    Matrix matrix;
    int visible;
    char pad_44[4];
    Model *model;
    char pad_4C[0x20];
    unsigned int color;
};

typedef struct {
    int voice;
    void *sound;
} Sound;

typedef struct {
    char pad_000[0x60];
    Vec3 start;
    char pad_06C[0xB8 - 0x6C];
    Matrix matrix;
    char pad_0F8[0x108 - 0xF8];
    unsigned char unk_108;
    char pad_109;
    unsigned char active;
    char pad_10B;
    Sound sounds[3];
} State;

typedef struct {
    int first;
    int second;
    int third;
    int fourth;
    Actor *actor;
    char pad_14[0x60];
    float exponent;
} Data;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    unsigned char step;
    char pad_47[0x54 - 0x47];
    Data *data;
    State *storage;
    char pad_5C[0x70 - 0x5C];
    float timer;
} Animation;

typedef struct {
    Vec3 normal;
    short surface;
    short flags;
    void *object;
    int kind;
} Hit;

typedef struct {
    char pad_0000[0x1C64];
    int previous_level;
} Progress;

extern int D_002201B4;
extern float D_00249F04;
extern int D_002221BC;
extern int D_002221C0;
extern int D_002B25C0[];
extern unsigned char D_0020F62C;
extern int D_00234170;
extern Progress *D_0020D12C;

extern void *memset(void *out, int value, unsigned int size);
extern float powf(float base, float exponent);
extern int func_020458(float height, float *drop, Hit *hit, Vec3 *position, int kind, int group, void *skip);
extern unsigned char func_027310(unsigned int index);
extern void func_028418(unsigned int value);
extern void func_07FAE8(Animation *animation, int notify);
extern void func_08B080(unsigned int value);
extern int func_119648(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f);
extern void *func_1364E8(unsigned int signature);
extern void func_1AB5D0(Actor *actor);

static __inline__ int Resolve(int *link)
{
    if (*link == 0)
        return 0;
    *link = D_002201B4 + *link;
    return 1;
}

static __inline__ int ResolveActor(Actor **link)
{
    Actor *actor;

    if (*link == 0)
        return 0;
    actor = (Actor *)(D_002201B4 + (int)*link);
    if (actor->visible == 0) {
        *link = 0;
        return 0;
    }
    *link = actor;
    return 1;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void DropToGround(Actor **link)
{
    Hit hit;
    float drop = 0.0f;
    Vec3 *position = &(*link)->matrix.position;

    if ((unsigned char)func_020458(position->y - D_00249F04, &drop, &hit, position, 8, 0, *link))
        (*link)->matrix.position.y -= drop;
}

int func_1ABA50(Animation *animation)
{
    State *state = animation->storage;
    Data *data = animation->data;

    memset(state, 0, sizeof(*state));
    state->active = 1;
    if (!Resolve(&data->first) || !Resolve(&data->second) || !ResolveActor(&data->actor)) {
        func_07FAE8(animation, 1);
        return 0;
    }
    DropToGround(&data->actor);
    state->matrix = data->actor->matrix;
    Copy(&state->start, &state->matrix.position);
    data->actor->model->callback = func_1AB5D0;
    data->actor->color = 0xFF000000;
    Resolve(&data->third);
    if (!Resolve(&data->fourth)) {
        func_07FAE8(animation, 1);
        return 0;
    }
    func_028418((unsigned int)animation);
    D_002221C0 = func_119648(D_002B25C0[D_002221BC], 0x18, 0, 1, 0, 1);
    animation->step = 0;
    animation->timer = 0.0f;
    if (D_0020F62C) {
        switch (D_00234170) {
        case 1:
            if (func_027310(2))
                animation->state = 1;
            break;
        case 2:
            if (func_027310(3))
                animation->state = 1;
            break;
        case 3:
            if (func_027310(4))
                animation->state = 1;
            break;
        case 4:
            if (func_027310(5) && D_0020D12C->previous_level != 15)
                animation->state = 1;
            break;
        case 5:
            if (func_027310(6))
                animation->state = 1;
            break;
        case 23:
            if (D_0020D12C->previous_level == 6)
                animation->state = 1;
            break;
        case 7:
            if (D_0020D12C->previous_level != 21 && func_027310(8))
                animation->state = 1;
            break;
        case 8:
            if (D_0020D12C->previous_level != 9)
                animation->state = 1;
            break;
        case 24:
            animation->state = 1;
            break;
        }
    }
    if (animation->state == 1)
        func_08B080(0x8000);
    state->unk_108 = 0;
    state->sounds[0].sound = func_1364E8(0xE63EF41E);
    state->sounds[0].voice = 0;
    state->sounds[1].sound = func_1364E8(0x9003CDBC);
    state->sounds[1].voice = 0;
    state->sounds[2].sound = func_1364E8(0x71304B1F);
    state->sounds[2].voice = 0;
    data->exponent = powf(data->exponent, STEP);
    return 1;
}
