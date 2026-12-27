/* RAC5 role
 * Symbol: func_145E88
 * Name: ElectroSoldierShot::update
 * Kind: recovered
 * Subsystem: Dreamtime / Enemy projectiles
 * Confidence: high
 * Behavior: Moves the electric shot of an electro soldier along its forward
 *   axis with a slightly wobbling speed and updates its three beams. When its
 *   range is used up it lets the beams shrink, stops its sound and removes the
 *   object. Every frame it draws a flash at its position, throws three upward
 *   sparks while the beams are active, and tests the segment covered since the
 *   last frame: some object classes are handed to their own functions, three
 *   classes are ignored and all others receive a hit.
 * Evidence: The class name comes from the callback table. func_01D088
 *   collects the objects along a segment, func_08EB98 draws a flash from
 *   position, colour and size, func_0DE2A0 creates a spark with a velocity,
 *   func_082CA0 stops a sound and func_07E7F0 removes an object. The three
 *   special classes are only known by the hash read from the info record.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x147160
 */

/* LEVEL_07.REL:0x175390 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *object, int kind, int damage, Vec4 *from, Vec3 *direction, Object *source, float force);
    unsigned int class_id;
} Info;

typedef struct {
    char pad_00[0x14];
    float length;
} BeamShape;

typedef struct {
    char pad_00[0x20];
    BeamShape *shape;
    float length;
    char pad_28[8];
    signed char state;
} Beam;

typedef struct {
    Beam *beams[3];
    float range;
    Vec3 pos;
    Vec3 last_pos;
    float speed;
    float force;
    void *sound;
} Shot;

struct Object {
    Matrix matrix;
    Info *info;
    char pad_44[2];
    unsigned char state;
    char pad_47[0x11];
    Shot *shot;
    char pad_5C[0x14];
    float travelled;
};

extern Vec3 D_001CE2C8;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_023F08(void);
extern void func_05D480(Beam *beam);
extern void func_072D30(void *sound);
extern void func_06F008(Object *object, int notify);
extern void func_07D868(Vec3 *pos, unsigned int colour, float size);
extern void func_0CA858(int emitter, Vec3 *pos, Vec3 *velocity, float size0, unsigned int colour0, unsigned int colour1, int a, float size1, float frames, float spin, float drag, float fade, int b, int c);
extern unsigned int func_01A298(Object **hits, int max, Vec3 *from, Vec3 *dir, float length, int a, int b, int c, int d);
extern void func_124AB0(void);
extern void func_124AB8(Object *object);
extern void func_17A9A0(void);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Abs(float x)
{
    return __builtin_fabsf(x);
}

static inline float RandomTo(float range)
{
    return range * ((float)rand() * 4.656612873077393e-10f);
}

static inline float Random(float low, float high)
{
    return low + RandomTo(high - low);
}

static inline float RandomSigned(void)
{
    return (float)rand() * (2.0f * 4.656612873077393e-10f) - 1.0f;
}

static inline float RandomAngle(void)
{
    return (float)rand() * (6.2831855f * 4.656612873077393e-10f) - 3.1415927f;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Multiply(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline void RandomUnit(Vec3 *v)
{
    float angle;
    float s;
    float c;
    float r;

    v->z = RandomSigned();
    angle = RandomAngle();
    SinCos(angle, &s, &c);
    r = Sqrt(1.0f - v->z * v->z);
    v->x = c * r;
    v->y = s * r;
}

static inline void UpdateBeam(Beam *beam)
{
    func_05D480(beam);
}

static inline signed char GetState(Beam *beam)
{
    return beam->state;
}

static inline void UpdateBeams(Shot *shot)
{
    unsigned int i;

    for (i = 0; i < 3; i++)
        UpdateBeam(shot->beams[i]);
}

static inline int BeamIs(Beam *beam, int state)
{
    return beam->state == state;
}

static inline void LimitSpeed(Shot *shot, float limit)
{
    if (limit < shot->speed)
        shot->speed = limit;
}

static inline float Normalize(Vec3 *d, const Vec3 *a, const Vec3 *fallback)
{
    float square = LengthSquared(a);
    float length;

    if (square < 2.384185791015625e-07f) {
        Copy(d, fallback);
        return 0.0f;
    }
    length = Sqrt(square);
    Multiply(d, a, 1.0f / length);
    return length;
}

static inline unsigned int Trace(Object **hits, int max, const Vec3 *from, const Vec3 *to, int a, int b, int c, int d)
{
    Vec3 delta;
    Vec3 dir;
    float length;

    Subtract(&delta, to, from);
    length = Normalize(&dir, &delta, &D_001CE2C8);
    return func_01A298(hits, max, (Vec3 *)from, &dir, length, a, b, c, d);
}

void func_145E88(Object *object)
{
    Shot *shot = object->shot;
    Vec3 flash;
    Vec3 spark;

    if (object->state == 0) {
        UpdateBeams(shot);
        object->travelled += shot->speed;
        if (object->travelled >= shot->range) {
            if (shot->beams[0]->state == 1) {
                unsigned int i;

                object->state = 1;
                for (i = 0; i < 3; i++)
                    shot->beams[i]->length = Abs(shot->beams[i]->shape->length) + 1.0f;
            }
            return;
        }
        Advance(&shot->pos, &shot->pos, &object->matrix.front, shot->speed);
        shot->speed += func_023F08() * (0.01f * STEP * STEP);
        LimitSpeed(shot, func_023F08() * (0.5f * STEP));
    } else if (object->state == 1) {
        if (BeamIs(shot->beams[0], 3)) {
            if (shot->sound != 0) {
                func_072D30(shot->sound);
                shot->sound = 0;
            }
            func_06F008(object, 1);
            return;
        }
        UpdateBeams(shot);
    }
    Copy(&flash, &shot->pos);
    flash.y += 1.0f;
    func_07D868(&flash, 0xFFFFFFFF, Random(0.1f, 3.0f));
    if (GetState(shot->beams[0]) == 1) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            RandomUnit(&spark);
            spark.y = Abs(spark.y);
            Scale(&spark, &spark, shot->speed + shot->speed);
            func_0CA858(0, &shot->pos, &spark, (0.7f * 30.0f / 25.0f), 0xFFFFFFFF, 0xFFFF0000, 0, 1.0f, 0.1f, 0.003f, 0.2f, 1.0f, 3, 0);
        }
        Copy(&flash, &shot->last_pos);
        flash.y += 1.0f;
        func_07D868(&flash, 0xFFFFFFFF, Random(0.1f, 3.0f));
    }
    {
        Object *hits[5];
        unsigned int count = Trace(hits, 5, &shot->last_pos, &shot->pos, 0x129, 0x101, 0x3E, 1);
        unsigned int i;

        for (i = 0; i < count; i++) {
            Object *target = hits[i];

            if (target != 0) {
                Info *info = target->info;

                if (info->class_id == 0xB2D1DADA) {
                    ((void (*)(Object *object))func_124AB0)(target);
                } else if (info->class_id == 0x2BD88B60) {
                    func_124AB8(target);
                } else if (info->class_id == 0x12F58CAF) {
                    ((void (*)(Object *object))func_17A9A0)(target);
                } else if (info->class_id != 0x36582BC7 && info->class_id != 0xAF517A7D && info->class_id != 0x967C7DB2 && info->hit != 0) {
                    Vec4 from;

                    Copy((Vec3 *)&from, &shot->last_pos);
                    from.w = 1.0f;
                    if (target->info->hit(target, 1, 2, &from, &object->matrix.front, object, shot->force) == 4)
                        object->travelled = shot->range;
                }
            }
        }
    }
    Copy(&object->matrix.pos, &shot->pos);
}
