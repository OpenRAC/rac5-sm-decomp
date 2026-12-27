/* RAC5 role
 * Symbol: func_1483A0
 * Name: AgentsRocketUpdate
 * Kind: descriptive
 * Subsystem: Weapons / Agents rocket
 * Confidence: high
 * Behavior: Moves a rocket along its forward axis by two thirds of a unit
 *   and ages it by one thirtieth of a second. After ten seconds, or when a
 *   small sphere test finds a contact that is not one of two ignored object
 *   classes, the rocket explodes. Otherwise it attaches its four effects to a
 *   matrix slightly behind the rocket and emits exhaust particles at a random
 *   angle.
 * Evidence: The class table names this slot AgentsRocket update. func_148A18
 *   plays the explosion and applies its damage, func_020278 is the sphere test
 *   and the owner effect is masked from it with flag 8, func_0EF948 updates
 *   each attached effect and func_0E1BB8 emits the particles. The two class
 *   identifiers are not resolved to names.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x149690
 */

/* LEVEL_02.REL:0x149690 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Class {
    char pad00[0x24];
    unsigned int id;
} Class;

typedef struct Target {
    char pad00[0x40];
    Class *cls;
} Target;

typedef struct Link {
    Vec3 direction;
    char pad0C[4];
    Matrix *matrix;
} Link;

typedef struct Effect {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0x22];
    Link link;
} Effect;

typedef struct State {
    Effect *owner;
    Effect *effects[4];
} State;

typedef struct Rocket {
    Matrix m;
    char pad40[0x18];
    State *state;
    char pad5C[0x14];
    float age;
} Rocket;

typedef struct Hit {
    Vec3 normal;
    int surface;
    Target *target;
    int kind;
} Hit;

typedef struct Exhaust {
    char pad00[0xC];
    float size;
} Exhaust;

extern Vec3 D_0022CE18;
extern Exhaust D_00230D88;
extern int rand(void);
extern float func_020278(Vec3 *contact, Hit *hit, const Vec4 *pos, float radius, int mask, int value, unsigned int excluded);
extern void func_148A18(Rocket *o, State *state);
extern void func_0EF948(Effect *effect);
extern void func_0E1BB8(int kind, const Vec3 *pos, const Vec3 *direction, unsigned int start, unsigned int end,
                        float speed, float size, float period, float decay, float angle,
                        const Rocket *matrix, int count, int texture);

static inline void AddScaled(Vec4 *d, const Vec4 *a, const Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Attach(Link *link, Matrix *matrix, const Vec3 *direction)
{
    link->matrix = matrix;
    link->direction.x = direction->x;
    link->direction.y = direction->y;
    link->direction.z = direction->z;
}

static inline float RandomUpTo(float limit)
{
    return (float)rand() * 4.656613e-10f * limit;
}

void func_1483A0(Rocket *o)
{
    State *state = o->state;
    Vec3 contact;
    Hit hit;
    float distance;

    AddScaled(&o->m.pos, &o->m.pos, &o->m.forward, (0.6666667f * STEP));
    o->age += (1.0f / 25.0f);
    if (o->age >= 10.0f) {
        func_148A18(o, state);
        return;
    }
    distance = 0.1f;
    if (state->owner != 0) {
        state->owner->flags |= 8;
        distance = func_020278(&contact, &hit, &o->m.pos, 0.1f, 0x68, 0, 0);
        state->owner->flags &= ~8;
    }
    if (distance != 0.1f) {
        if (hit.kind == 2) {
            unsigned int id = hit.target->cls->id;

            if (id == 0x462E4E09 || id == 0x36919224)
                return;
        }
        func_148A18(o, state);
    } else {
        Matrix tail;
        Vec3 back;
        Vec3 direction;
        Vec3 origin;
        unsigned int i;

        CopyMatrix(&tail, &o->m);
        AddScaled(&tail.pos, &tail.pos, &tail.forward, -0.2f);
        Negate(&back, &D_0022CE18);
        for (i = 0; i < 4; i++) {
            Effect *effect = state->effects[i];

            if (effect != 0) {
                Attach(&effect->link, &tail, &back);
                func_0EF948(effect);
            }
        }
        Negate(&direction, &D_0022CE18);
        Scale(&origin, &D_0022CE18, -0.7f);
        func_0E1BB8(0, &origin, &direction, 0x99FFFFFF, 0, (0.16666667f * STEP), D_00230D88.size, 0.4f, 0.001f,
                    -3.1415927f + RandomUpTo(6.2831855f), o, 3, 14);
    }
}
