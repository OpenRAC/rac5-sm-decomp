/* RAC5 role
 * Symbol: func_04A188
 * Name: SweepActorTouches
 * Kind: descriptive
 * Subsystem: Actor / Collision
 * Confidence: high
 * Behavior: Sweeps the body of an actor along its movement of this frame. It
 *   collects the objects near the middle of the path, applies the damage of a
 *   hazard and of a pushing object that the path touches, moves the actor to
 *   the touch point for the latter, and starts a delay of 60 frames for each
 *   kind before it can hurt again.
 * Evidence: func_049A08 fills the list of near objects around the middle of
 *   the path with half its length plus a margin of 0.4. func_0DAD88 and
 *   func_0E27C0 test the path against one object, func_0499C8 applies a share
 *   of the full health read by func_02ED98, rounded up with ceilf, and
 *   func_094278 posts a message. The meaning of the two object lists is
 *   inferred from their use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x04A188, LEVEL_21.REL + 0x04A188; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x04A188 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0x14];
    void *mesh;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
} Model;

typedef struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Object;

typedef struct Tuning {
    char pad00[0x7C];
    float push;
    float hazard;
} Tuning;

typedef struct Class {
    char pad00[0x54];
    Tuning *tuning;
} Class;

typedef struct Actor {
    char pad000[0x30];
    Vec3 pos;
    char pad03C[0x560];
    void *body;
    char pad5A0[0x704];
    Class *info;
    char padCA8[0x30];
    float pushDelay;
    float hazardDelay;
    char padCE0[0xC];
    Object *last;
} Actor;

typedef struct Found {
    Object *hazards[8];
    int hazardCount;
    Object *others[16];
    int otherCount;
    Object *pushers[32];
    int pusherCount;
} Found;

typedef struct Health {
    unsigned int current;
    float most;
} Health;

extern Vec3 D_0016C608;
extern char D_00163028[];

extern float sqrtf(float x);
extern float ceilf(float x);
extern void func_049A08(Found *found, Vec3 *center, float radius);
extern void *func_0F4D88(void);
extern int func_0DAD88(float *distanceSquared, float *hitTravel, Vec4 *contact, Vec3 *start, Vec3 *direction, void *mesh, float length, Object *o, void *vertices, float radius);
extern void func_0F4D60(void *body, int kind);
extern Health func_02ED98(Actor *a);
extern void func_0499C8(Actor *a, float amount);
extern int func_094278(char *line, int index, unsigned int flags);
extern void func_0F4D90(Object *o, Vec3 *point);
extern void func_0F4DA0(void);
extern void func_049C50(Actor *a, void *track);
extern void func_0F4D40(void);
extern int func_0E27C0(float *distance, Vec4 *sphere, Vec3 *start, Vec3 *direction, float a, float length, float b);
extern void func_049B38(Actor *a, void *track, float length);
extern void func_0F4D48(void);
extern void func_04A090(Found *found, int keep, int set);
extern void func_049D18(Actor *a, Vec3 *movement, void *track);

#define POST_MESSAGE(line, index) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 16 of 311 words differ */ \
        func_094278(line, index, 0xFFFFFFFF); \
    } while (0)

static inline void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void Set(Vec3 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void Middle(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    Set(o, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static inline void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static inline void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Direction(Vec3 *o, const Vec3 *v, const Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-7f) {
        Set(o, fallback->x, fallback->y, fallback->z);
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    Scale(o, scale, v);
    return length;
}

static inline float Most(Actor *a)
{
    return func_02ED98(a).most;
}

void func_04A188(Actor *a, Vec3 *movement, void *track)
{
    Vec3 start;
    Vec3 direction;
    Vec3 center;
    Found found;
    Vec4 sphere;
    float distanceSquared;
    float hitTravel;
    float distance;
    float length;
    Object **p;
    Object **end;
    Object **q;
    Object **last;

    Sub(&start, &a->pos, movement);
    length = Direction(&direction, movement, &D_0016C608);
    Middle(&center, &start, &a->pos);
    func_049A08(&found, &center, length * 0.5f + 0.4f);
    if (a->hazardDelay <= 0.0f)
        for (p = found.hazards, end = p + found.hazardCount; p != end; p++) {
            Object *o = *p;
            Tuning *tuning;
            void *mesh = o->model->parts[o->part].mesh;
            void *vertices = func_0F4D88();

            if (!func_0DAD88(&distanceSquared, &hitTravel, &sphere, &start, &direction, mesh, length, o, vertices, 0.4f))
                continue;
            func_0F4D60(a->body, 3);
            func_0F4D60(a->body, 5);
            tuning = a->info->tuning;
            func_0499C8(a, (float)(int)ceilf(tuning->hazard * Most(a)));
            POST_MESSAGE(D_00163028, -0x74);
            a->last = o;
            {
                Vec3 point;

                point.x = a->pos.x;
                point.y = a->pos.y + 0.75f;
                point.z = a->pos.z;
                func_0F4D90(o, &point);
                ((void (*)(Vec3 *point))func_0F4DA0)(&point);
            }
            a->hazardDelay = 60.0f;
            func_049C50(a, track);
        }
    else
        a->hazardDelay -= 1.0f;
    if (a->pushDelay <= 0.0f)
        for (q = found.pushers, last = q + found.pusherCount; q != last; q++) {
            Object *o = *q;
            Tuning *tuning;

            ((void (*)(Vec4 *sphere, Object *o))func_0F4D40)(&sphere, o);
            if (func_0E27C0(&distance, &sphere, &start, &direction, sphere.w, length, 0.4f)) {
                AddScaled(&a->pos, &start, &direction, distance);
                func_049B38(a, track, length);
                tuning = a->info->tuning;
                func_0499C8(a, (float)(int)ceilf(tuning->push * Most(a)));
                a->pushDelay = 60.0f;
                ((void (*)(Object *o))func_0F4D48)(o);
            }
        }
    else
        a->pushDelay -= 1.0f;
    func_04A090(&found, -1, 8);
    func_049D18(a, movement, track);
    func_04A090(&found, -9, 0);
}
