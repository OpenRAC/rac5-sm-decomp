/* RAC5 role
 * Symbol: func_196DE0
 * Name: UpdateLightningAttack
 * Kind: descriptive
 * Subsystem: Weapons / Lightning attack
 * Confidence: high
 * Behavior: Per-frame update of a lightning attack object. It copies the
 *   position of the optional source node and of the target body, raised by a
 *   height, into the object. While the attack is not finished it advances its
 *   effect: when the effect plays for the first time, the target callback is
 *   called with the damage, a horizontal push vector scaled by the inverse of
 *   a class value is computed and passed to the class damage method, a
 *   positional sound is played and the object enters state 1; when the effect
 *   has ended it is released. In state 1 it draws two glows at random angles
 *   with a fading alpha, and enters state 2 when the fade value reaches zero.
 * Evidence: The class callback table names LightningAttack::update.
 *   func_09F108 queues a sprite record from position, flags, colour and four
 *   floats, func_204438 converts the fade value to an integer alpha, and
 *   func_07FAE8 is called with 1 as other objects do at the end of their life.
 *   The meaning of the callback arguments 0 and 1 and of the class value at
 *   offset 0x10 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x196DE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x196DE0 */
extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct Target Target;
typedef struct Attack Attack;

typedef struct {
    void *pad_00;
    int (*damaged)(Target *target, Attack *attack, Vec2 *push, int a, int b);
    char pad_08[8];
    float weight;
} TargetClass;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Target *target, int a, int b, Vec3 *from, int c, float damage, int kind);
} TargetCallbacks;

struct Target {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    TargetCallbacks *callbacks;
};

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Node;

typedef struct {
    char pad_00[0x30];
    signed char state;
} Effect;

typedef struct {
    int pad_00;
    unsigned int outer;
    unsigned int inner;
} Colors;

typedef struct {
    Target *body;
    TargetClass *class_info;
} TargetLink;

typedef struct {
    TargetLink *target;
    float height;
    float damage;
    Effect *effect;
    Colors *colors;
    Node *source;
    int kind;
    void *sound;
} Work;

struct Attack {
    char pad_00[0x20];
    Vec3 from;
    float from_w;
    Vec3 pos;
    char pad_3C[9];
    unsigned char finished;
    unsigned char state;
    char pad_47[0x11];
    Work *work;
    char pad_5C[0x14];
    float fade;
};

extern Vec3 D_00231818;
extern int D_002B2670;
extern unsigned int D_0020F934;
extern unsigned int D_0020D138;

extern int func_204438(float value);
extern void func_06FB68(Effect *effect);
extern void func_06FFE0(Effect *effect);
extern void func_06FAA8(Effect *effect);
extern void func_07FAE8(Attack *attack, int mode);
extern void func_09F108(Vec3 *pos, unsigned int flags, int a, float width, float height, float c, float s, int b);
extern int SND_PlayPositionalSound(void *sound, const void *position, float volume, void *link, unsigned int flags) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline int IsDone(Effect *effect)
{
    return effect->state == 3;
}

static inline int IsPlaying(Effect *effect)
{
    return effect->state == 1;
}

static inline void SubXZ(Vec2 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static inline void CopyXZ(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static inline void Scale(Vec2 *d, const Vec2 *a, float k)
{
    d->x = k * a->x;
    d->z = k * a->z;
}

static inline float Random(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

static inline void SetLength(Vec2 *v, float length, const Vec3 *other)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 2.384185791015625e-07f) {
        CopyXZ(v, other);
    } else {
        Scale(v, v, length / Sqrt(square));
    }
}

static inline void DrawGlow(Vec3 *pos, unsigned int flags, int color, float size)
{
    float angle = Random(-3.1415927f, 3.1415927f);
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_09F108(pos, flags, color, size, size, c, s, -1000);
}

void func_196DE0(Attack *attack)
{
    Work *work = attack->work;
    Target *target;
    Vec2 push;
    unsigned int outer_flags;
    unsigned int inner_flags;
    int outer;
    int inner;
    int alpha;

    if (work->source != 0)
        Copy(&attack->from, &work->source->pos);
    Copy(&attack->pos, &work->target->body->pos);
    attack->pos.y += work->height;

    if (!attack->finished) {
        func_06FB68(work->effect);
        if (IsDone(work->effect)) {
            if (attack->state == 2) {
                func_07FAE8(attack, 1);
                return;
            }
            attack->finished = 1;
            func_06FFE0(work->effect);
            func_06FAA8(work->effect);
            work->effect = 0;
        } else if (IsPlaying(work->effect) && attack->state == 0) {
            target = work->target->body;
            if (target->callbacks->hit != 0)
                target->callbacks->hit(target, 0, 1, &attack->from, 0, work->damage, work->kind);
            SubXZ(&push, &target->pos, &attack->from);
            SetLength(&push, 0.20000002f / work->target->class_info->weight, &D_00231818);
            if (work->sound != 0)
                SND_PlayPositionalSound(work->sound, &attack->pos, 0.0f, 0, D_0020D138);
            work->target->class_info->damaged(target, attack, &push, 0, 0);
            attack->state = 1;
            attack->fade = 1.0f;
        }
    }
    if (attack->state == 1) {
        inner_flags = (D_002B2670 << 16) | 0x80001041;
        outer_flags = (D_002B2670 << 16) | 0x88001041;
        alpha = func_204438(attack->fade * 255.9f) << 24;
        outer = (work->colors->outer & 0xFFFFFF) | alpha;
        inner = (work->colors->inner & 0xFFFFFF) | alpha;
        D_0020F934 = -1;
        DrawGlow(&attack->pos, outer_flags, outer, 1.0f);
        DrawGlow(&attack->pos, inner_flags, inner, 1.5f);
        attack->fade -= 0.14285715f;
        if (attack->fade <= 0.0f) {
            attack->state = 2;
            if (attack->finished == 1)
                func_07FAE8(attack, 1);
        }
    }
}
