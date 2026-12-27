/* RAC5 role
 * Symbol: func_16EB58
 * Name: BreakObjectIntoSparks
 * Kind: descriptive
 * Subsystem: Level objects / Breakable
 * Confidence: high
 * Behavior: Plays the break sound when it is loaded, creates the broken
 *   model at the position of the object, releases the intact model and throws
 *   twelve sparks from random points above the object with random velocities.
 *   Then it updates the parent object when that one is active, and releases
 *   the object itself.
 * Evidence: Model lookup by hash in D_0021BD50 followed by func_082E40, two
 *   calls of func_082F58 (release), twelve calls of rand-driven func_0EB5D8
 *   (particle start). The meaning of the parent update func_169208 is not
 *   established.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x16FEB8
 */

/* LEVEL_02.REL:0x16FEB8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int hash;
    unsigned char pad28[0x1C];
} Model;

typedef struct {
    unsigned char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    unsigned char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct Object Object;

typedef struct {
    Object *reserved;
    Object *intact;
    Object *broken;
    Object *parent;
} State;

struct Object {
    Matrix matrix;
    unsigned char pad40[0x14];
    State *state;
    unsigned char pad58[0x0C];
    unsigned int flags;
};

extern ModelTable *D_0021BD50;
extern Sound *D_0021C534;
extern unsigned int D_00234E90;
extern int D_00234EA0;
extern const float D_00234E60;
extern Matrix D_0022CD40;

extern int rand(void);
extern Object *func_082E40(Model *model, int variant, Object *owner, int alpha);
extern void func_082F58(Object *object, int notify);
extern void func_169208(Object *object, int mode);
extern void func_0872A0(Object *object, Sound *sound, void *handle, int loop, int c4, int b1, unsigned char priority,
                        int b0, float f0, float f1, float f2, float f3);
extern void func_12C460(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void func_0EB5D8(int kind, Vec3 *position, Vec3 *direction, float life, float rotation, float width, float height,
                        float spin, float f5, unsigned int color, float alpha, int a, int b, float f7, int c, int d, int e,
                        unsigned int mask);

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0)
        func_0872A0(object, sound, 0, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

static __inline__ Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0021BD50->count; i++) {
        if (D_0021BD50->models[i].hash == hash)
            return &D_0021BD50->models[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int hash, int variant, Object *owner, int alpha)
{
    Model *model = FindModel(hash);

    if (model == 0)
        return 0;
    return func_082E40(model, variant, owner, alpha);
}

static __inline__ void CopyVector(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static __inline__ Vec3 *Xyz(Vec4 *v)
{
    return (Vec3 *)v;
}

void func_16EB58(Object *object)
{
    /* FAKEMATCH: Keep the state in s3 so the particle mask takes s4. */
    register State *state __asm__("$19") = object->state;
    unsigned int i;

    PlaySound(object, D_0021C534);
    state->broken = Create(D_00234E90, D_00234EA0, state->intact, 0xFF);
    CopyMatrix(&state->broken->matrix, &D_0022CD40);
    CopyVector(&state->broken->matrix.position, &object->matrix.position);
    func_082F58(state->intact, 1);
    state->intact = 0;
    for (i = 0; i < 12; i++) {
        Vec4 point;
        Vec3 velocity;
        unsigned int mask = 0xFFFFFFFF;
        float delay, spin, turn, life;

        point.x = 0.0f;
        point.y = RandomRange(0.0f, 0.6f);
        point.z = RandomRange(0.15f, -0.3f);
        point.w = 1.0f;
        func_12C460(&point, &object->matrix, &point);
        velocity.x = RandomRange(0.09f, -0.18f);
        velocity.y = RandomRange(0.18f, -0.09f);
        velocity.z = RandomRange(0.09f, -0.18f);
        delay = RandomRange(0.0f, D_00234E60);
        spin = RandomRange((0.20000002f * STEP), -(0.40000004f * STEP));
        turn = RandomRange(0.0f, D_00234E60);
        life = RandomRange(0.2f, -0.4f);
        func_0EB5D8(0, Xyz(&point), &velocity, life, (0.005f * STEP * STEP), 25.0f, 12.5f, spin, turn, 0x50B09060, 1.0f, 1,
                    (i & 1) ? 0x11 : 0x12, delay, 0, 0, 0, mask);
    }
    if (state->parent && (state->parent->flags & 1))
        func_169208(state->parent, 0);
    func_082F58(object, 1);
}
