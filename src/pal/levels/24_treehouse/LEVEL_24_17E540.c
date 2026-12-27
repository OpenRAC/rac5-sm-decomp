/* RAC5 role
 * Symbol: func_17E540
 * Name: RatchetShipAnimation_activate
 * Kind: descriptive
 * Subsystem: Level objects / Ship
 * Confidence: high
 * Behavior: Prepares the landed ship of a level. It clears the state record,
 *   turns the stored offsets of the data record into pointers, moves the ship
 *   actor down to the ground, saves its matrix, hides its color and loads
 *   three sounds. When D_001C6DEC is set, the level number decides from the
 *   levels already reached and the previous level whether the state starts at
 *   1; in that state one input flag is disabled. It returns 0 and removes the
 *   object when a needed link is missing, and 1 otherwise.
 * Evidence: The function is the activate slot of the class
 *   RatchetShipAnimation. D_001D7A14 is the base of the level links,
 *   func_01EA28 measures the distance to the ground, func_076D68 removes an
 *   object, func_11FB68 looks up a sound and func_024FB0 reads a flag of the
 *   progress record by level number. The meaning of state 1 beyond its use as
 *   a start state is inferred.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x17F958
 */

/* LEVEL_24.REL:0x17F958 */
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

extern int D_001D7A14;
extern float D_001FB604;
extern int D_001D997C;
extern int D_001D9980;
extern int D_00263C80[];
extern unsigned char D_001C6DEC;
extern int D_001EB570;
extern Progress *D_001C4C2C;

extern void *memset(void *out, int value, unsigned int size);
extern float powf(float base, float exponent);
extern int func_01EA28(float height, float *drop, Hit *hit, Vec3 *position, int kind, int group, void *skip);
extern unsigned char func_024FB0(unsigned int index);
extern void func_025EB0(unsigned int value);
extern void func_076D68(Animation *animation, int notify);
extern void func_081088(unsigned int value);
extern int func_105120(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f);
extern void *func_11FB68(unsigned int signature);
extern void func_17E0C0(Actor *actor);

static __inline__ int Resolve(int *link)
{
    if (*link == 0)
        return 0;
    *link = D_001D7A14 + *link;
    return 1;
}

static __inline__ int ResolveActor(Actor **link)
{
    Actor *actor;

    if (*link == 0)
        return 0;
    actor = (Actor *)(D_001D7A14 + (int)*link);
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

    if ((unsigned char)func_01EA28(position->y - D_001FB604, &drop, &hit, position, 8, 0, *link))
        (*link)->matrix.position.y -= drop;
}

int func_17E540(Animation *animation)
{
    State *state = animation->storage;
    Data *data = animation->data;

    memset(state, 0, sizeof(*state));
    state->active = 1;
    if (!Resolve(&data->first) || !Resolve(&data->second) || !ResolveActor(&data->actor)) {
        func_076D68(animation, 1);
        return 0;
    }
    DropToGround(&data->actor);
    state->matrix = data->actor->matrix;
    Copy(&state->start, &state->matrix.position);
    data->actor->model->callback = func_17E0C0;
    data->actor->color = 0xFF000000;
    Resolve(&data->third);
    if (!Resolve(&data->fourth)) {
        func_076D68(animation, 1);
        return 0;
    }
    func_025EB0((unsigned int)animation);
    D_001D9980 = func_105120(D_00263C80[D_001D997C], 0x18, 0, 1, 0, 1);
    animation->step = 0;
    animation->timer = 0.0f;
    if (D_001C6DEC) {
        switch (D_001EB570) {
        case 1:
            if (func_024FB0(2))
                animation->state = 1;
            break;
        case 2:
            if (func_024FB0(3))
                animation->state = 1;
            break;
        case 3:
            if (func_024FB0(4))
                animation->state = 1;
            break;
        case 4:
            if (func_024FB0(5) && D_001C4C2C->previous_level != 15)
                animation->state = 1;
            break;
        case 5:
            if (func_024FB0(6))
                animation->state = 1;
            break;
        case 23:
            if (D_001C4C2C->previous_level == 6)
                animation->state = 1;
            break;
        case 7:
            if (D_001C4C2C->previous_level != 21 && func_024FB0(8))
                animation->state = 1;
            break;
        case 8:
            if (D_001C4C2C->previous_level != 9)
                animation->state = 1;
            break;
        case 24:
            animation->state = 1;
            break;
        }
    }
    if (animation->state == 1)
        func_081088(0x8000);
    state->unk_108 = 0;
    state->sounds[0].sound = func_11FB68(0xE63EF41E);
    state->sounds[0].voice = 0;
    state->sounds[1].sound = func_11FB68(0x9003CDBC);
    state->sounds[1].voice = 0;
    state->sounds[2].sound = func_11FB68(0x71304B1F);
    state->sounds[2].voice = 0;
    data->exponent = powf(data->exponent, STEP);
    return 1;
}
