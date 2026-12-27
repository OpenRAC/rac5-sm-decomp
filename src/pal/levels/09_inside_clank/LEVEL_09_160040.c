/* RAC5 role
 * Symbol: func_160040
 * Name: Beam_Start
 * Kind: descriptive
 * Subsystem: Dreamtime / Beam effect
 * Confidence: medium
 * Behavior: Starts a beam object. It aims from the object position, raised
 *   by 0.5, toward the X and Z of a target, stores the length and the unit
 *   direction, and shortens the length to the first obstacle found while the
 *   proxy of the owner is ignored. The direction is copied to the object's
 *   forward row, the start and end points are stored 0.2 higher, three effects
 *   are created between them, the width and lifetime are set and the beam
 *   sound is started.
 * Evidence: func_0200D0 is the ray test that returns a distance, func_06AA88
 *   and func_06AAD8 allocate and set up an effect, and func_07D450 starts a
 *   sound voice from the record at D_001F12D8. The word beam is inferred from
 *   the two end points, width and effect set-up.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x161378
 */

/* LEVEL_09.REL:0x161378 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct {
    float distance;
    char pad04[0x1C];
} Contact;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Proxy;

typedef struct {
    char pad00[0x64];
    Proxy *proxies;
} Pool;

typedef struct {
    unsigned short proxyIndex;
    unsigned char pad02;
    unsigned char proxyPool;
} Owner;

typedef struct {
    char *effects[3];
    float length;
    Vec3 end;
    Vec3 start;
    float width;
    float life;
    char *voice;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[0xA];
    unsigned char ready;
    char pad47[0x11];
    State *state;
} Object;

extern Pool D_00216E78[];
extern char D_001F1290[];
extern Sound *D_001F12D8[1];
extern char D_00201A88[];

extern float sqrtf(float x);
extern int func_0200D0(float distance, float *out, Contact *contact, Vec3 *origin, Vec3 *direction, unsigned int mask, unsigned int value, unsigned int kind);
extern char *func_06AA88(void);
extern void func_06AAD8(char *effect, char *source, Vec3 *start, Vec3 *end, char *texture);
extern void func_07D450(Object *object, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float ratio0, float ratio1, float ratio2, float ratio3);

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *v, Vec3 *by)
{
    v->x += by->x;
    v->y += by->y;
    v->z += by->z;
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ Proxy *GetProxy(Owner *owner)
{
    return &D_00216E78[owner->proxyPool].proxies[owner->proxyIndex];
}

static __inline__ void Ignore(Proxy *proxy)
{
    proxy->flags |= 8;
}

static __inline__ void Restore(Proxy *proxy)
{
    proxy->flags &= ~8;
}

static __inline__ void StartSound(Object *object, Sound *sound, char **voice)
{
    if (sound != 0) {
        func_07D450(object, sound, voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
}

void func_160040(Object *object, Vec3 *target, Owner *owner, float life)
{
    State *state = object->state;
    Vec3 start;
    Vec3 end;
    Contact contact;
    float distance;
    float length;
    unsigned int i;

    Copy(&start, &object->position);
    end.x = target->x;
    end.y = start.y + 0.5f;
    end.z = target->z;
    start.y = end.y;
    Sub(&state->end, &end, &start);
    length = Length(&state->end);
    state->length = length;
    Scale(&state->end, 1.0f / length);
    if (owner->proxyIndex != 0xFFFF)
        Ignore(GetProxy(owner));
    if (func_0200D0(state->length, &distance, &contact, &start, &state->end, 0x828, 0, 0))
        state->length = distance;
    if (owner->proxyIndex != 0xFFFF)
        Restore(GetProxy(owner));
    Copy(&object->forward, &state->end);
    Add(&state->end, &object->position);
    object->position.y += 0.2f;
    Copy(&state->start, &object->position);
    state->end.y += 0.2f;
    for (i = 0; i < 3; i++) {
        state->effects[i] = func_06AA88();
        func_06AAD8(state->effects[i], D_001F1290, &state->start, &state->end, D_00201A88);
    }
    state->width = (0.10000001f * STEP);
    state->life = life;
    StartSound(object, D_001F12D8[0], &state->voice);
    object->ready = 0;
}
