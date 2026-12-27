/* RAC5 role
 * Symbol: func_1A7DF8
 * Name: RegisterHitTarget
 * Kind: descriptive
 * Subsystem: Weapons / Area effect
 * Confidence: high
 * Behavior: Damages one target, and when the damage callback does not report
 *   0 or 1, creates a marker object on it and fills the next free record of
 *   the effect: marker, amount computed for the target, random duration
 *   between 0.2 and 0.5, length of the forward vector, position and a random
 *   unit direction. Sets flags on target and marker, increments the record
 *   count and returns 1, or returns 0 when nothing was recorded.
 * Evidence: The damage callback of the target class receives entry 206 of
 *   D_00202958, func_078FF0 creates the marker from one of two class keys
 *   chosen by the animation pointer, and the count at offset 4 of the state
 *   indexes 44-byte records. The meaning of the amount from func_14E598 and
 *   the name of the effect are unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1A92A0
 */

/* LEVEL_09.REL:0x1A92A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    unsigned int variant;
    char pad24[0x10];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x18];
    int (*damage)(Obj *self, int element, int hitClass, Vec3 *pos, Vec3 *dir, Obj *source, float amount);
} Class;

typedef struct {
    Obj *marker;
    float speed;
    Vec3 position;
    int phase;
    Vec3 direction;
    float duration;
    int amount;
} Hit;

typedef struct {
    int f00;
    int count;
    Hit hits[1];
} State;

struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    unsigned char idx;
    char pad45[3];
    void *anim;
    char pad4C[0xC];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern Registry *D_001F0890;
extern DamageInfo D_00202958[];
extern Obj *D_0021CE5C;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_14E598(Obj *o);
extern Obj *func_078FF0(Entry *entry, unsigned int id, Obj *parent, int slot);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F0890->count; i++) {
        if (D_001F0890->entries[i].id == id)
            return &D_001F0890->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_id, unsigned int id, Obj *parent)
{
    Entry *entry = FindEntry(class_id);

    if (entry == 0)
        return 0;
    return func_078FF0(entry, id, parent, 0xFF);
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline int Damage(Obj *target, int kind, Vec3 *pos, Vec3 *dir, Obj *source)
{
    DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_00202958[kind];
    return target->class->damage(target, info->element, info->hitClass, pos, dir, source, DamageOf(info));
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomBetween(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline unsigned int MarkerClass(void *anim, unsigned int animated, unsigned int rigid)
{
    return anim != 0 ? animated : rigid;
}

int func_1A7DF8(Obj *self, Obj *target, int unused)
{
    State *state;
    unsigned int id;
    unsigned int variant;
    int amount;
    Obj *marker;

    if (target == 0)
        return 0;
    state = self->state;
    id = MarkerClass(target->anim, 0x7CC3E9BD, 0xF3AEA8BD);
    variant = target->class->recs[target->idx].variant;
    amount = func_14E598(target);
    if ((unsigned int)Damage(target, 206, 0, 0, D_0021CE5C) < 2)
        return 0;
    marker = Create(id, variant, target);
    if (marker == 0)
        return 0;
    target->flags |= 0x20000;
    marker->flags |= 0x20000;
    marker->flags |= 0x10;
    state->hits[state->count].marker = marker;
    state->hits[state->count].phase = 0;
    state->hits[state->count].amount = amount;
    state->hits[state->count].duration = RandomBetween((0.20000001788139343f * STEP), (0.5f * STEP));
    state->hits[state->count].speed = Length(&target->forward);
    Copy(&state->hits[state->count].position, &target->pos);
    RandomDirection(&state->hits[state->count].direction);
    state->count++;
    return 1;
}
