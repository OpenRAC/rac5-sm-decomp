/* RAC5 role
 * Symbol: func_164AB0
 * Name: SpawnLobbedObject
 * Kind: descriptive
 * Subsystem: Objects / Projectiles
 * Confidence: medium
 * Behavior: Creates an object of a fixed class at the start point and
 *   remembers its owner. It gives the object a horizontal velocity toward the
 *   target, scaled by a global speed factor, and a vertical velocity that
 *   brings it to the height of the target after the flight time. Targets
 *   closer than three units are moved out to three units. When start and
 *   target coincide horizontally the object is removed again.
 * Evidence: The class key is searched in the table of D_0021BD50,
 *   func_082E40 creates an object of a class, func_082F58 removes it,
 *   func_027610 returns a factor that depends on a global setting and
 *   func_0F0510 registers the object with the parameters D_00233B00. The name
 *   of the class is not known.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x165E00
 */

/* LEVEL_02.REL:0x165E00 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Class {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Class;

typedef struct ObjectPool {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ObjectPool;

typedef struct Flight {
    Vec3 velocity;
    int owner;
} Flight;

typedef struct Obj {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x18];
    Flight *flight;
} Obj;

extern ObjectPool *D_0021BD50;
extern char D_00233B00[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern Obj *func_082E40(Class *cls, int a, int b, int c);
extern void func_082F58(Obj *o, int notify);
extern float func_027610(void);
extern void func_0F0510(Obj *o, char *params);

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0021BD50->count; i++) {
        if (D_0021BD50->classes[i].key == key)
            return &D_0021BD50->classes[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_082E40(cls, 0, 0, 0xFF);
}

static inline void Copy(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline float SetLength2D(Vec3 *v, float length)
{
    float sq = v->x * v->x + v->z * v->z;
    float len;

    if (sq < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(sq);
    sq = length / len;
    v->x = sq * v->x;
    v->z = sq * v->z;
    return len;
}

static inline unsigned char IsNearZero(float x)
{
    if (!(fabsf(x) <= 0.00001f))
        return 0;
    return 1;
}

void func_164AB0(int owner, Vec4 *from, Vec3 *to)
{
    Obj *o = Create(0xFEA49CD7);

    if (o != 0) {
        Flight *flight = o->flight;
        Vec3 aim;
        float dist;
        float speed;
        float time;

        flight->owner = owner;
        Copy(&o->pos, from);
        flight->velocity.x = to->x - from->x;
        flight->velocity.z = to->z - from->z;
        dist = SetLength2D(&flight->velocity, 1.0f);
        if (IsNearZero(dist)) {
            func_082F58(o, 1);
            return;
        }
        if (dist < 3.0f) {
            aim.x = from->x + flight->velocity.x * 3.0f;
            aim.z = from->z + flight->velocity.z * 3.0f;
            aim.y = to->y;
            to = &aim;
        }
        speed = func_027610() * 0.32f;
        flight->velocity.x *= speed;
        flight->velocity.z *= speed;
        time = dist / speed;
        flight->velocity.y = (to->y - from->y) / time + time * (0.001388889f * STEP * STEP);
        func_0F0510(o, D_00233B00);
    }
}
