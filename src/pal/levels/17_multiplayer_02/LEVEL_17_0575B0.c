/* RAC5 role
 * Symbol: func_0575B0
 * Name: UpdateScriptedMotion
 * Kind: descriptive
 * Subsystem: Multiplayer / Actor motion
 * Confidence: medium
 * Behavior: Advances the scripted motion of an actor according to its phase.
 *   It waits 16 frames and then moves and turns the actor to the target matrix
 *   in four frames, drifts by the stored step, falls with gravity until the
 *   ground is found, plays the landing animation, or bounces on a spring until
 *   the ground is reached. In every phase but the first a sphere test pushes
 *   the actor out of walls, and a frontal wall hit while falling turns the
 *   actor to face the wall. The final matrix is copied to the visible model.
 * Evidence: The phase halfword at 0x108 indexes the seven entry jump table
 *   and the next phase is written to D_001DCB80 + 0x44. The frame count, the
 *   target matrix and the two orientations of D_001DCB80 are used with the
 *   quaternion helpers func_1020F8, func_101F68 and func_1020D0. func_045298
 *   is the ground test with a height result and func_01D618 is the sphere
 *   collision with a Hit record. Which game object starts this motion is not
 *   known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0576D8
 */

/* LEVEL_17.REL:0x0576D8 */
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
    unsigned char pad_00[0x24];
    unsigned int key;
} ContactType;

typedef struct {
    unsigned char pad_00[0x40];
    ContactType *type;
} Contact;

typedef struct {
    Matrix matrix;
    unsigned char pad_40[0xC2];
    unsigned short animationMode;
    unsigned char pad_104[4];
    unsigned short phase;
    unsigned char pad_10A[0x1D2];
    float lowerHeight, upperHeight;
    unsigned char pad_2E4[0x50];
    Contact *contact;
    unsigned char pad_338[0x34];
    int transitionTime;
    unsigned char pad_370[0x22C];
    Matrix *visible;
} Actor;

typedef struct {
    Vec4 from, to;
    unsigned char pad_20[0xC];
    Vec3 step;
    float springVelocity;
    unsigned char pad_3C[8];
    int nextPhase;
    unsigned int frames;
    Matrix *target;
    unsigned char skipGround;
} Motion;

typedef struct {
    float stiffness, damping, limit;
} Spring;

typedef struct {
    Vec3 normal;
    unsigned short flags, material;
    void *object;
    int kind;
    unsigned char pad_18[8];
} Hit;

extern Motion D_001DCB80;
extern Vec3 D_001B6F00;
extern Spring D_001B6F10;
extern float D_0018E324;
extern const float D_001B62A4, D_001B62A8, D_001B62AC;

extern void func_103B00(Vec3 *out, Matrix *matrix, Vec3 *local);
extern void func_1020F8(Vec4 *out, Matrix *matrix);
extern Vec4 *func_101F68(Vec4 *out, Vec4 *a, Vec4 *b, float blend);
extern Matrix *func_1020D0(Matrix *out, Vec4 *orientation);
extern int func_045298(Actor *actor, float *height, void *filter, int *kind, Vec3 *normal, float bias, float distance);
extern int func_070188(Matrix *part, int mode);
extern void func_0703D8(Matrix *part, unsigned int animation, float blend, int offset, int active, float time);
extern int func_01D618(Vec4 *position, Vec3 *point, Vec3 *correction, Vec3 *offset, float *distance, Hit *hit,
                       Vec4 *center, int flags, int filter, int unused, float radius);
extern float sqrtf(float value);

static __inline__ void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void Vec3_Add(Vec3 *r, Vec3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

static __inline__ void Vec3_Scale(Vec3 *r, float scale)
{
    r->x *= scale;
    r->y *= scale;
    r->z *= scale;
}

static __inline__ void Vec3_Negate(Vec3 *r, Vec3 *a)
{
    r->x = -a->x;
    r->y = -a->y;
    r->z = -a->z;
}

static __inline__ float Vec3_Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Vec3_Cross(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Vec3_Normalize(Vec3 *r)
{
    float length2 = Vec3_Dot(r, r);

    if (!(length2 < 2.384185791015625e-7f))
        Vec3_Scale(r, 1.0f / sqrtf(length2));
}

static __inline__ void Matrix_Copy(Matrix *dst, Matrix *src)
{
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->position.x = src->position.x;
    dst->position.y = src->position.y;
    dst->position.z = src->position.z;
    dst->position.w = src->position.w;
}

static __inline__ void SetHeight(Actor *actor, float height)
{
    actor->matrix.position.y = height;
    actor->lowerHeight = height;
    actor->upperHeight = height;
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring_Update(Spring *spring, float *value, float *velocity, float target, int steps)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int i;

    for (i = 0; i < steps; i++) {
        *velocity = (target - *value) * stiffness - *velocity * damping;
        if (limit < *velocity)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

void func_0575B0(Actor *actor)
{
    Vec4 position;
    Vec4 orientation;
    Hit hit;
    Vec3 point, correction, offset;

    switch (actor->phase) {
    case 1:
        if (++D_001DCB80.frames < 16)
            break;
        if (D_001DCB80.frames == 16) {
            func_103B00((Vec3 *)&position, D_001DCB80.target, &D_001B6F00);
            Vec3_Sub(&D_001DCB80.step, (Vec3 *)&position, (Vec3 *)&actor->matrix.position);
            Vec3_Scale(&D_001DCB80.step, 0.25f);
            func_1020F8(&D_001DCB80.from, &actor->matrix);
            func_1020F8(&D_001DCB80.to, D_001DCB80.target);
        }
        if (D_001DCB80.frames < 20) {
            Vec3_Add((Vec3 *)&actor->matrix.position, &D_001DCB80.step);
            if (D_001DCB80.frames < 20) {
                float blend = ((float)D_001DCB80.frames + 1.0f - 16.0f) / 4.0f;

                func_101F68(&orientation, &D_001DCB80.from, &D_001DCB80.to, blend);
                func_1020D0(&actor->matrix, &orientation);
            }
        }
        break;
    case 2:
        Vec3_Add((Vec3 *)&actor->matrix.position, &D_001DCB80.step);
        break;
    case 3: {
        float height;
        int clear;

        D_001DCB80.step.y -= 0.04f;
        Vec3_Add((Vec3 *)&actor->matrix.position, &D_001DCB80.step);
        height = 0.0f;
        if (D_001DCB80.skipGround)
            break;
        clear = func_045298(actor, &height, 0, 0, 0, 0.0f, D_001B62A4);
        if (actor->contact && actor->contact->type->key == 0xB90E7A60) {
            actor->animationMode = 0x46;
            SetHeight(actor, height);
        } else if (!clear) {
            SetHeight(actor, height);
            D_001DCB80.nextPhase = 4;
        }
        break;
    }
    case 4:
    case 7:
        if (func_070188(actor->visible, 0)) {
            actor->animationMode = 0;
            actor->transitionTime = 0;
            func_0703D8(actor->visible, 0, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 5:
        if (func_070188(actor->visible, 0))
            D_001DCB80.nextPhase = 6;
        break;
    case 6: {
        float ground;
        int steps = (int)(D_0018E324 * 59.998802f);
        int limit = 2;

        Spring_Update(&D_001B6F10, &D_001DCB80.step.y, &D_001DCB80.springVelocity, (0.083333336f * STEP), *Min(&steps, &limit));
        actor->matrix.position.y -= D_001DCB80.step.y;
        ground = 0.0f;
        if (!func_045298(actor, &ground, 0, 0, 0, 0.0f, D_001B62A4)) {
            SetHeight(actor, ground);
            D_001DCB80.nextPhase = 7;
        }
        break;
    }
    }

    if (actor->phase != 1) {
        float distance;
        float y;

        Vec3_Copy((Vec3 *)&position, (Vec3 *)&actor->matrix.position);
        position.w = D_001B62A8;
        position.y += D_001B62AC;
        if (func_01D618(&position, &point, &correction, &offset, &distance, &hit, &position, 0x68, 0, 0, position.w) &&
            actor->phase == 3 && Vec3_Dot(&hit.normal, (Vec3 *)&actor->matrix.forward) <= -0.866f) {
            D_001DCB80.nextPhase = 5;
            Vec3_Negate((Vec3 *)&actor->matrix.forward, &hit.normal);
            Vec3_Cross((Vec3 *)&actor->matrix.right, (Vec3 *)&actor->matrix.up, (Vec3 *)&actor->matrix.forward);
            actor->matrix.right.w = 0.0f;
            Vec3_Normalize((Vec3 *)&actor->matrix.right);
            Vec3_Cross((Vec3 *)&actor->matrix.up, (Vec3 *)&actor->matrix.forward, (Vec3 *)&actor->matrix.right);
            actor->matrix.up.w = 0.0f;
        }
        y = position.y - D_001B62AC;
        actor->matrix.position.x = position.x;
        if (actor->matrix.position.y < y)
            actor->matrix.position.y = y;
        actor->matrix.position.z = position.z;
    }
    Matrix_Copy(actor->visible, &actor->matrix);
}
