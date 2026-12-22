/* RAC5 role
 * Symbol: func_166510
 * Name: AdvanceProjectile
 * Kind: descriptive
 * Subsystem: Projectiles / Collision
 * Confidence: high
 * Behavior: Moves a projectile from one point to another: tests the path
 *   against the level first, then collects up to 32 objects on it, calls the
 *   damage callback of every object whose class differs from its own, and
 *   clears a flag of its data when the player body was hit under two
 *   conditions. When the level or an object was hit it reports an impact at
 *   the end point and returns 1, otherwise it returns 0.
 * Evidence: func_01E640 decides between the immediate impact and the object
 *   pass, func_01A5D0 fills the object list, the damage amount comes from
 *   D_001C2160 indexed by D_001C3920 minus 16, and func_1663D0 receives the
 *   end point with the negated up vector. The meaning of the two conditions
 *   behind func_035DB0 and func_021FE0 is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x166510; one complete USA placement
 */

/* LEVEL_17.REL:0x166510 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    int (*damage)(Obj *self, float amount, int element, int hitClass, Vec4 *pos, Vec4 *dir, Obj *source);
} Model;

typedef struct {
    char pad00[0x14];
    void *shape;
    char pad18[4];
    unsigned char active;
} Data;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} State;

struct Obj {
    char pad00[0x10];
    Vec4 up;
    char pad20[0x20];
    Model *model;
    char pad44[0x10];
    Data *data;
    State *state;
};

typedef struct {
    char pad00[0x59C];
    Obj *body;
} Player;

typedef struct {
    Vec4 position;
    Vec4 normal;
} Contact;

typedef struct {
    float values[4][8];
} Tuning;

extern Vec4 D_001C01C8;
extern int D_001C3920;
extern Tuning D_001C2160;
extern Player *D_00195714;

extern float sqrtf(float x);
extern int func_01E640(float length, int *surface, Contact *contact, Vec4 *from, Vec4 *dir, int a, int b, int c);
extern unsigned int func_01A5D0(Obj **out, int max, Vec4 *from, Vec4 *dir, float length, int a, int b, int c, int d);
extern void func_125460(void);
extern int func_035DB0(Player *player);
extern int func_021FE0(int a, int b, int c);
extern void func_1663D0(Obj *o, Vec4 *point, Vec4 *normal);

static inline void Sub(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Negate(Vec4 *d, const Vec4 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec4 *d, const Vec4 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline float Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Direction(Vec4 *out, const Vec4 *v, float square, const Vec4 *fallback)
{
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f) {
        Copy(out, fallback);
        return 0.0f;
    }
    length = sqrtf(square);
    inverse = 1.0f / length;
    Scale(out, v, inverse);
    return length;
}

static inline float Heading(Vec4 *out, const Vec4 *v, float square)
{
    return Direction(out, v, square, &D_001C01C8);
}

static inline void SetShapeFlags(void *shape, int mask, int value)
{
    if (shape != 0)
        ((void (*)(void *shape, int mask, int value))func_125460)(shape, mask, value);
}

static inline float GetTuning(int column)
{
    return D_001C2160.values[D_001C3920 - 16][column];
}

static inline int Damage(Obj *target, float amount, int element, int hitClass, Vec4 *pos, Vec4 *dir, Obj *source)
{
    return target->model->damage(target, amount, element, hitClass, pos, dir, source);
}

static inline unsigned int FindObjects(Obj **out, int max, Vec4 *from, Vec4 *dir, float length)
{
    return func_01A5D0(out, max, from, dir, length, 0x129, 0x101, 0xFFFF, 1);
}

int func_166510(Obj *o, Vec4 *from, Vec4 *to)
{
    Contact contact;
    Vec4 dir;
    Vec4 normal;
    Obj *found[32];
    Vec4 delta;
    Vec4 heading;
    Vec4 *step;
    int surface;
    float length;
    State *state;
    Data *data;
    unsigned int count;
    unsigned int i;
    int hit;

    data = o->data;
    state = o->state;
    Sub(&dir, to, from);
    length = Normalize(&dir);
    if (func_01E640(length, &surface, &contact, from, &dir, 0x29, 0, 0) != 0)
        goto impact;
    SetShapeFlags(data->shape, -1, 8);
    state->flags |= 8;
    step = &delta;
    Sub(&delta, to, from);
    length = Heading(&heading, step, Dot(&delta, &delta));
    count = FindObjects(found, 32, from, &heading, length);
    state->flags &= ~8;
    SetShapeFlags(data->shape, ~8, 0);
    hit = 0;
    if (count == 0)
        return 0;
    for (i = 0; i < count; i++) {
        Obj *other = found[i];

        if (other->model == o->model)
            continue;
        hit = 1;
        if (other->model != 0 && other->model->damage != 0) {
            Sub(&delta, to, from);
            Damage(other, GetTuning(1), 1, 1, from, step, o);
            if (other == D_00195714->body && func_035DB0(D_00195714) && func_021FE0(7, 16, -1))
                data->active = 0;
        }
    }
    if (hit) {
    impact:
        Negate(&normal, &o->up);
        func_1663D0(o, to, &normal);
        return 1;
    }
    return 0;
}
