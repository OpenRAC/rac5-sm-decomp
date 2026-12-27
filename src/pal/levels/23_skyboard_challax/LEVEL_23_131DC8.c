/* RAC5 role
 * Symbol: func_131DC8
 * Name: UpdateAgentsGrenade
 * Kind: descriptive
 * Subsystem: Weapons / Thrown charge
 * Confidence: medium
 * Behavior: Moves a thrown grenade by one step. It counts the remaining time
 *   down, traces the step of 0.075 with func_01E0E8 while the thrower is
 *   hidden from the trace, and either bounces the velocity at half speed off a
 *   surface or lets it fall and move on. The grenade is then turned around its
 *   right axis, and its basis is made orthogonal and halved again once every
 *   few frames. When the time is over, after three bounces, or when it meets
 *   an object outside three class ids, func_132620 sets it off.
 * Evidence: The function is the update slot of the AgentsGrenade class. The
 *   charge record at 0x58 holds the velocity, the thrower, the spin and the
 *   bounce count; func_116F20 reflects the velocity about the contact normal,
 *   and func_132620 applies blast damage around the object. The frame counter
 *   D_001C73B8 modulo the class count selects the object that is straightened.
 *   The three class ids are not named.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x133048
 */

/* LEVEL_23.REL:0x133048 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[12];
} Rotation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad00[0x0C];
    Object *objects;
    char pad10[0x14];
    int id;
    char pad28[8];
    unsigned int count;
} Class;

typedef struct {
    Vec3 velocity;
    Object *thrower;
    float spin;
    unsigned char bounces;
} Charge;

struct Object {
    Matrix matrix;
    Class *cls;
    char pad44[0x14];
    Charge *charge;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
    char pad74[0x0C];
};

typedef struct {
    Vec4 normal;
    Object *object;
    int kind;
    char pad18[8];
} Contact;

extern unsigned int D_001C73B8;

extern float sqrtf(float x);
extern float func_01E0E8(Vec4 *point, Contact *contact, Vec4 *from, float step, int a, int b, int c);
extern void func_114E98(Rotation *out, Vec3 *axis, float angle);
extern void func_1166A0(Object *out, Object *a, Rotation *b);
extern void func_116F20(Vec3 *out, Vec3 *in, Vec4 *normal);
extern void func_12BA70(Object *object, int mask, int bits);
extern void func_132620(Object *object, Charge *charge);

static __inline__ float Length(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(square);
}

static __inline__ void ScaleTo(Vec3 *out, Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Scale3(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Scale4(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Add(Vec4 *v, Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Double(Vec3 *out, Vec4 *v)
{
    out->x = v->x + v->x;
    out->y = v->y + v->y;
    out->z = v->z + v->z;
}

static __inline__ void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Straighten(Matrix *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void func_131DC8(Object *object)
{
    Charge *charge = object->charge;
    Vec3 step;
    Vec4 point;
    Contact contact;
    Rotation rotation;
    Vec3 axis;
    float speed;
    float distance;
    int bounced;

    object->time -= 1.0f;
    if (object->time <= 0.0f) {
        func_132620(object, charge);
        return;
    }
    if (charge->thrower && (charge->thrower->flags & 7) != 1)
        charge->thrower = 0;
    speed = Length(&charge->velocity);
    ScaleTo(&step, &charge->velocity, 1.0f / speed);
    if (charge->thrower)
        func_12BA70(charge->thrower, -1, 8);
    distance = func_01E0E8(&point, &contact, &object->matrix.position, 0.075f, 0x68, 0, 0);
    if (charge->thrower)
        func_12BA70(charge->thrower, ~8, 0);
    bounced = 0;
    if (distance != 0.075f) {
        if (contact.kind == 2) {
            int id = contact.object->cls->id;

            if (id != 0x462E4E09 && id != 0x36919224 && id != 0x3026F4E7) {
                func_132620(object, charge);
                return;
            }
        } else {
            bounced = 1;
        }
    }
    if (bounced) {
        AddScaled(&object->matrix.position, &point, &contact.normal, 0.085f);
        func_116F20(&charge->velocity, &step, &contact.normal);
        Scale3(&charge->velocity, speed * 0.5f);
        charge->spin *= 0.5f;
        charge->bounces++;
    } else {
        charge->velocity.y += -(0.0033333339f * STEP * STEP);
        Add(&object->matrix.position, &charge->velocity);
    }
    if (charge->bounces >= 3) {
        func_132620(object, charge);
        return;
    }
    Double(&axis, &object->matrix.right);
    func_114E98(&rotation, &axis, charge->spin);
    func_1166A0(object, object, &rotation);
    if (object - object->cls->objects == D_001C73B8 % object->cls->count) {
        Straighten(&object->matrix);
        Scale4(&object->matrix.right, 0.5f);
        Scale4(&object->matrix.up, 0.5f);
        Scale4(&object->matrix.forward, 0.5f);
    }
}
