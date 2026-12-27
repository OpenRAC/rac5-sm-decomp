/* RAC5 role
 * Symbol: func_12D368
 * Name: UpdateBlasterShot
 * Kind: descriptive
 * Subsystem: Weapon / Blaster shot
 * Confidence: high
 * Behavior: Per-frame update of a blaster shot. After five times the frame
 *   rate of its player it removes itself. Otherwise it moves by its velocity,
 *   traces the way from the old position and, on a hit that is not the body of
 *   the player, shortens the movement to 85 percent of the free distance and
 *   plays the impact sound. A hit object that can take damage receives it
 *   once, and a successful hit can spawn a linked object for the current
 *   target. Each call ends with the trail from the old position.
 * Evidence: The object is the update slot of the class BlasterShot.
 *   func_01F520 fills a hit record with a point, an object and a kind, and
 *   D_001C10A8 is the damage table whose entry is scaled by D_001D1930 for
 *   kinds 1 and 2. func_12F900 emits particles between the shot and the given
 *   point. What category 2 of func_0225A8 means and the exact use of the flag
 *   at +0xA4 are not established.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x12E5E8
 */

/* LEVEL_17.REL:0x12E5E8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct Class {
    char pad00[0x20];
    int (*damage)(Object *target, int element, int hitClass, const Vec4 *from, const Vec4 *way, Object *source, float amount);
} Class;

typedef struct DamageInfo {
    int kind;
    float amount;
    int element;
    int hitClass;
} DamageInfo;

typedef struct Player {
    char pad000[0xF8];
    int gadget;
    char pad0FC[0x4A0];
    Object *body;
    char pad5A0[0x444];
    float rate;
} Player;

typedef struct State {
    Player *player;
    int damage;
    char pad08[4];
    Object *target;
    Vec3 velocity;
    char pad1C[0x80];
    float travelled;
    char padA0[4];
    unsigned int flags;
} State;

struct Object {
    char pad00[0x30];
    Vec4 pos;
    Class *class;
    char pad44[0x14];
    State *state;
    char pad5C[0x14];
    float timer;
};

typedef struct Hit {
    Vec4 point;
    Object *object;
    int kind;
    char pad18[8];
} Hit;

extern const DamageInfo D_001C10A8[];
extern float D_001D1930;
extern struct {
    void *sound;
} D_001B0B5C;
extern unsigned int D_001950E4;

extern float sqrtf(float x);
extern void func_06FF78(Object *o, int a);
extern void func_07E960(const Vec4 *pos, unsigned int color, float radius);
extern int func_01F520(float *distance, Hit *hit, const Vec4 *from, const Vec3 *direction, int mask, int a, int b, float length);
extern int func_014F80(Player *player, int kind, Object *object, int result);
extern int func_0225A8(unsigned int index, int column);
extern Object *func_12CE30(Object *o, Player *player);
extern void func_12B5F8(Object *target, Object *child);
extern void func_12F900(Object *o, const Vec4 *from);
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline void Copy4(Vec4 *o, const Vec4 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
    o->w = a->w;
}

static inline void Set4(Vec4 *o, float x, float y, float z, float w)
{
    o->x = x;
    o->y = y;
    o->z = z;
    o->w = w;
}

static inline void Set(Vec4 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void Copy(Vec3 *o, const Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static inline void Add(Vec4 *o, const Vec4 *a, const Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static inline void Sub(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Direction(Vec3 *o, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-7f) {
        Copy(o, v);
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    Scale(o, scale, v);
    return length;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(square < 2.3841858e-7f)) {
        scale = 1.0f / Sqrt(square);
        Set(v, v->x * scale, v->y * scale, v->z * scale);
    }
}

static inline float Amount(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
        return info->amount;
    case 1:
    case 2:
        return D_001D1930 * info->amount;
    default:
        return info->amount;
    }
}

static inline int Damage(Object *target, int kind, const Vec4 *from, const Vec4 *way, Object *source)
{
    const DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_001C10A8[kind];
    return target->class->damage(target, info->element, info->hitClass, from, way, source, Amount(info));
}

void func_12D368(Object *o)
{
    Vec4 from;
    Vec4 to;
    Hit hit;
    Vec3 direction;
    float distance;
    float length;
    State *state = o->state;
    Player *player = state->player;
    Object *child;

    o->timer += 1.0f;
    if (o->timer >= player->rate * (5.0000997f / STEP)) {
        func_06FF78(o, 1);
        return;
    }
    Copy4(&from, &o->pos);
    Add(&o->pos, &o->pos, &state->velocity);
    Copy4(&to, &o->pos);
    func_07E960(&to, 0xFF3FCCFF, 10.0f);
    length = Direction(&direction, &state->velocity);
    if ((unsigned char)func_01F520(&distance, &hit, &from, &direction, 0x28, 0, 0, length) && hit.object != player->body) {
        Scale(&state->velocity, distance * 0.85f, &direction);
        Add(&o->pos, &from, &state->velocity);
        state->travelled = distance * 0.85f;
        if (hit.kind == 2 && hit.object != state->target) {
            if (hit.object->class->damage != 0) {
                Vec4 way;

                Sub(&way, &o->pos, &from);
                Normalize(&way);
                if (func_014F80(state->player, 2, hit.object, Damage(hit.object, state->damage, &from, &way, o))) {
                    if (func_0225A8(2, state->player->gadget) == 2) {
                        child = func_12CE30(o, state->player);
                        if (child != 0) {
                            func_12B5F8(state->target, child);
                            child->state->player = state->player;
                        }
                    }
                }
            }
        }
        state->flags |= 1;
        if (D_001B0B5C.sound != 0)
            SND_PlayPositionalSound(D_001B0B5C.sound, &o->pos, 0.0f, 0, D_001950E4);
    }
    {
        Vec4 start;

        Set4(&start, from.x, from.y, from.z, from.w);
        func_12F900(o, &from);
    }
}
