/* RAC5 role
 * Symbol: func_10F2A0
 * Name: UpdateActorMove
 * Kind: descriptive
 * Subsystem: Actor states / Movement
 * Confidence: medium
 * Behavior: Advances the phase of an actor move. When the phase reaches 1
 *   the position becomes the origin plus the whole move vector, the handler
 *   for leaving the current state runs, and the actor enters state 3. Before
 *   that the position is the origin plus the move scaled by a shaped distance.
 *   When phase times rate plus lead is not negative it starts an effect once,
 *   rebuilds and scales the two transforms at +0x9C and +0xCC, and stores 1
 *   minus that value at +0x3B8.
 * Evidence: D_00170198 holds, for each kind, a table of 0x1C-byte rows whose
 *   words at +8 and +0xC are called on entering and leaving a state.
 *   func_0FCE88 adds an entry to a three-slot ring and func_0FD100 initializes
 *   it from a preset.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10F2A0, LEVEL_21.REL + 0x10F2A0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10F2A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    char pad_00[4];
    void (*update)(Actor *actor);
    void (*enter)(Actor *actor);
    void (*leave)(Actor *actor);
    char pad_10[0xC];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    int kind;
    char pad_04[0x78];
    char preset[4];
} Config;

struct Actor {
    char pad_00[4];
    int state;
    char pad_08[4];
    float phase;
    float step;
    float ease;
    float slope;
    float length;
    Vec3 move;
    unsigned char started;
    char pad_2D[3];
    float lead;
    float rate;
    char pad_38[4];
    float local[9];
    Vec3 position;
    float parent[12];
    float world[12];
    float tip[12];
    char ring[0x110];
    Vec3 origin;
    char pad_218[0x18];
    float scale;
    char pad_234[0xA0];
    Config *config;
    char pad_2D8[0xE0];
    float fade;
};

extern StateSet D_00170198[];
extern Vec3 D_001700A8;
extern float D_002EFE48;
extern Vec3 D_002ECBA8;

extern void func_0FD140(void *out, void *entry, float weight);
extern char *func_0FCE88(char *ring, int tag, float weight);
extern void func_0FD100(char *handle, char *preset);
extern void func_10D440(Actor *actor, Vec3 *target);
extern void func_0EC3A0(float *out, float *a, float *b);
extern void func_0ECE10(int flag, float *basis, float x, float y, float z);
extern void func_0EC9F8(float *out, void *unused, const float *in, float x, float y, float z);

static __inline__ void Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ float Ease(float phase, float ease, float slope, float length)
{
    float time = phase * length;
    float left = length - time;

    if (left >= ease * length) {
        return time + time;
    }
    return 1.0f - (1.0f - phase) * slope * left;
}

static __inline__ void SetState(Actor *actor, int state)
{
    State *entry;

    entry = &D_00170198[actor->config->kind].states[actor->state];
    if (entry->leave != 0) {
        entry->leave(actor);
    }
    actor->state = state;
    entry = &D_00170198[actor->config->kind].states[state];
    if (entry->enter != 0) {
        entry->enter(actor);
    }
}

static __inline__ void Translate(float *out, const float *in, const Vec3 *offset)
{
    func_0EC9F8(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void ScaleAll(float *basis, float scale)
{
    func_0ECE10(0, basis, scale, scale, scale);
}

void func_10F2A0(Actor *actor)
{
    Config *config;
    float phase;
    float distance;
    float tail;
    float scale;

    config = actor->config;
    phase = actor->phase + actor->step;
    if (phase >= 1.0f) {
        Add3(&actor->position, &actor->origin, &actor->move);
        SetState(actor, 3);
    } else {
        actor->phase = phase;
        distance = Ease(phase, actor->ease, actor->slope, actor->length);
        AddScaled(&actor->position, &actor->origin, &actor->move, distance);
        tail = phase * actor->rate + actor->lead;
        if (tail >= 0.0f) {
            if (!actor->started) {
                actor->started = 1;
                func_0FD100(func_0FCE88(actor->ring, (int)func_0FD140, 0.095238097012043f), config->preset);
            }
            func_10D440(actor, &D_002ECBA8);
            func_0EC3A0(actor->world, actor->parent, actor->local);
            ScaleAll(actor->world, actor->scale);
            scale = D_002EFE48;
            Translate(actor->tip, actor->world, &D_001700A8);
            ScaleAll(actor->tip, scale);
            actor->fade = 1.0f - tail;
        }
    }
}
