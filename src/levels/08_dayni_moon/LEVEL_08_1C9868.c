/* RAC5 role
 * Symbol: func_1C9868
 * Name: BreakAtHit
 * Kind: inferred
 * Subsystem: Effects / Impact
 * Confidence: medium
 * Behavior: Reaction of an object to an accepted hit. It clears one word of
 *   the object's state, sets the mode byte to 3 and flag 0x20, and builds a
 *   horizontal frame that points from the hitting object to this one. It then
 *   emits a burst of 100 particles at the hit point half a unit above the
 *   object, an emission of 40 at the object, and plays a sound there when the
 *   sound exists. Nothing is returned.
 * Evidence: The caller at 0x1C9AB8 runs it when the touching object counts
 *   as an accepted hit. func_22D3C8 and func_110EE0 receive a record, a count
 *   and two zero floats like the particle emitters; SND_PlayPositionalSound
 *   receives the object position. The class of the object is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C9868; one complete USA placement
 */

/* LEVEL_08.REL:0x1C9868 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 dir;
    Vec3 pos;
    float f30;
    float f34;
    float f38;
    const void *shape;
} Burst;

typedef struct {
    Vec3 pos;
    float f0C;
    float f10;
    float f14;
    float f18;
    const void *shape;
} Puff;

typedef struct {
    int f00;
    int f04;
    char emitter[0x14];
    float height;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char mode;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
} Obj;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Target;

extern const Vec3 D_00261B08;
extern const char D_003E8AC8[];
extern const char D_003E8B00[];
extern void *D_0025205C;
extern void *D_00252064;
extern unsigned int D_0023CB38;

extern float sqrtf(float x);
extern void func_22D3C8(void *emitter, Burst *desc, int count, float a, float b);
extern void func_110EE0(void *system, Puff *desc, int count, float a, float b);
extern void SND_PlayPositionalSound(void *sound, const Vec3 *pos, float f, void **out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void SetLength2D(Vec3 *v, float length)
{
    float len;

    len = v->x * v->x + v->z * v->z;
    if (len < 2.3841858e-7f)
        return;
    len = length / sqrtf(len);
    v->x = len * v->x;
    v->z = len * v->z;
}

static inline void Normalize2D(Vec3 *v)
{
    SetLength2D(v, 1.0f);
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

void func_1C9868(Obj *obj, Target *target, Vec2 *hit)
{
    State *state = obj->state;
    Burst b;
    Puff p;

    state->f04 = 0;
    obj->mode = 3;
    obj->flags |= 0x20;
    b.dir.y = 0.0f;
    b.dir.x = obj->pos.x - target->pos.x;
    b.dir.z = obj->pos.z - target->pos.z;
    Normalize2D(&b.dir);
    Copy(&b.up, &D_00261B08);
    Cross(&b.side, &b.up, &b.dir);
    b.pos.x = hit->x;
    b.pos.y = obj->pos.y + 0.5f;
    b.pos.z = hit->y;
    b.f30 = 0.0f;
    b.f34 = 0.0f;
    b.f38 = 0.75f;
    b.shape = D_003E8AC8;
    state->height = obj->pos.y;
    func_22D3C8(state->emitter, &b, 100, 0.0f, 0.0f);
    Copy(&p.pos, &obj->pos);
    p.pos.y += 0.5f;
    p.f0C = 0.0f;
    p.f10 = 0.75f;
    p.f14 = -1.0f;
    p.f18 = 1.0f;
    p.shape = D_003E8B00;
    func_110EE0(D_0025205C, &p, 40, 0.0f, 0.0f);
    if (D_00252064)
        SND_PlayPositionalSound(D_00252064, &obj->pos, 0.0f, 0, D_0023CB38);
}
