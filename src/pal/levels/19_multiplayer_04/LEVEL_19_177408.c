/* RAC5 role
 * Symbol: func_177408
 * Name: RecordEffectHit
 * Kind: descriptive
 * Subsystem: Weapons / Area effect
 * Confidence: medium
 * Behavior: Handles one object caught by an effect. Six known classes run
 *   their own reaction, any other class receives damage through its handler;
 *   when the object accepts it, a marker object is created on it, both get a
 *   flag bit, and the next record of the effect stores the marker, the speed,
 *   the position, a random direction and a random duration. Returns 1 when a
 *   record was added, else 0. The third argument, 0 in the known caller, is
 *   not read.
 * Evidence: The class id selects func_159D38, func_137CD8, func_139370,
 *   func_13C2B0, func_13BB48 or func_13AFA0, otherwise the handler is called
 *   with entry 206 of D_001CEE28; the marker comes from the class registry
 *   D_001B5A20 through func_06F898, and rand, cosf and sqrtf build the
 *   direction. The original names of the effect and of the six classes are not
 *   known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1787C0
 */

/* LEVEL_19.REL:0x1787C0 */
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
    unsigned int id;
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

extern Registry *D_001B5A20;
extern DamageInfo D_001CEE28[];
extern Obj *D_001E47AC;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float D_001E07B0;
extern void func_159D38(Obj *o);
extern int func_137CD8(Obj *o, int a, int now, int b);
extern int func_139370(Obj *o, int a, int now, int b);
extern int func_13C2B0(Obj *o, int a, int now);
extern int func_13BB48(Obj *o, int a, int now);
extern int func_13AFA0(Obj *o, int a, int now);
extern Obj *func_06F898(Entry *entry, unsigned int id, Obj *parent, int slot);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001B5A20->count; i++) {
        if (D_001B5A20->entries[i].id == id)
            return &D_001B5A20->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_id, unsigned int id, Obj *parent)
{
    Entry *entry = FindEntry(class_id);

    if (entry == 0)
        return 0;
    return func_06F898(entry, id, parent, 0xFF);
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
        return info->damage;
    case 1:
    case 2:
        return D_001E07B0 * info->damage;
    default:
        return info->damage;
    }
}

static inline int Damage(Obj *target, int kind, Vec3 *pos, Vec3 *dir, Obj *source)
{
    Class *class = target->class;
    DamageInfo *info;
    int result = -1;

    if (class->damage != 0) {
        info = &D_001CEE28[kind];
        result = class->damage(target, info->element, info->hitClass, pos, dir, source, DamageOf(info));
    }
    return result;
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

int func_177408(Obj *self, Obj *target, int unused)
{
    State *state;
    unsigned int id;
    unsigned int variant;
    unsigned int kind;
    int result;
    Obj *marker;

    if (target == 0)
        return 0;
    state = self->state;
    id = MarkerClass(target->anim, 0x7CC3E9BD, 0xF3AEA8BD);
    variant = target->class->recs[target->idx].variant;
    result = 3;
    kind = target->class->id;
    if (kind == 0x9A64B044)
        func_159D38(target);
    else if (kind == 0x0B3B7040)
        func_137CD8(target, 0, 1, 0);
    else if (kind == 0x189A6DE7)
        func_139370(target, 0, 1, 0);
    else if (kind == 0xBF73E912)
        func_13C2B0(target, 0, 1);
    else if (kind == 0x360E2299)
        func_13BB48(target, 0, 1);
    else if (kind == 0xAD3532E4)
        func_13AFA0(target, 0, 1);
    else
        result = Damage(target, 206, 0, 0, D_001E47AC);
    if ((unsigned int)result < 2)
        return 0;
    marker = Create(id, variant, target);
    if (marker == 0)
        return 0;
    target->flags |= 0x20000;
    marker->flags |= 0x20000;
    marker->flags |= 0x10;
    state->hits[state->count].marker = marker;
    state->hits[state->count].phase = 0;
    state->hits[state->count].amount = 0;
    state->hits[state->count].duration = RandomBetween((0.20000001788139343f * STEP), (0.5f * STEP));
    state->hits[state->count].speed = Length(&target->forward);
    Copy(&state->hits[state->count].position, &target->pos);
    RandomDirection(&state->hits[state->count].direction);
    state->count++;
    return 1;
}
