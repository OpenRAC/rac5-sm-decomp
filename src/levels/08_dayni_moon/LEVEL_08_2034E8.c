/* RAC5 role
 * Symbol: func_2034E8
 * Name: SpawnSpinningParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Takes one element from a particle stream and does nothing when
 *   none is granted. It gives the particle a velocity along the given
 *   direction with a random speed, a copy of the given matrix scaled by the
 *   emitter scale, a unit spin axis perpendicular to the direction, a random
 *   spin rate and a random lifetime.
 * Evidence: func_0AA518 is the stream allocator and rand supplies the speed,
 *   spin and lifetime from ranges in the emitter settings. The axis is the
 *   normalized cross product of D_00261B08 and the direction, or of the matrix
 *   forward vector when the direction is nearly vertical. The kind of particle
 *   is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2034E8; one complete USA placement
 */

/* LEVEL_08.REL:0x2034E8 */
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

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Settings {
    char pad00[0xC];
    float speed_low;
    float speed_high;
    float spin_low;
    float spin_high;
    int life_low;
    int life_high;
} Settings;

typedef struct Emitter {
    char pad00[0x48];
    float scale;
    char pad4C[0xA0];
    Settings *settings;
} Emitter;

typedef struct Particle {
    Matrix matrix;
    Vec3 velocity;
    int life;
    Vec3 axis;
    float spin;
} Particle;

extern Vec3 D_00261B08;

extern Particle *func_0AA518(int *granted, Emitter *emitter, int count);
extern void func_13A0E0(Matrix *out, int unused, Matrix *in, float x, float y, float z);
extern int rand(void);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandInt(int low, int high)
{
    return low + RandBelow(high - low);
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void CopyMatrix(Matrix *to, Matrix *from)
{
    to->forward.x = from->forward.x;
    to->forward.y = from->forward.y;
    to->forward.z = from->forward.z;
    to->forward.w = from->forward.w;
    to->right.x = from->right.x;
    to->right.y = from->right.y;
    to->right.z = from->right.z;
    to->right.w = from->right.w;
    to->up.x = from->up.x;
    to->up.y = from->up.y;
    to->up.z = from->up.z;
    to->up.w = from->up.w;
    to->position.x = from->position.x;
    to->position.y = from->position.y;
    to->position.z = from->position.z;
    to->position.w = from->position.w;
}

static __inline__ void ScaleMatrix(Matrix *out, Matrix *in, float k)
{
    func_13A0E0(out, 0, in, k, k, k);
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(s < 2.384185791015625e-07f)) {
        inv = 1.0f / Sqrt(s);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void UnitCross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    Cross(out, a, b);
    Normalize(out);
}

void func_2034E8(Emitter *emitter, Matrix *at, Vec3 *direction, float scale)
{
    int granted;
    Particle *p;
    Settings *settings;

    p = func_0AA518(&granted, emitter, 1);
    if (granted != 0) {
        settings = emitter->settings;
        Scale(&p->velocity, direction, RandRange(settings->speed_low, settings->speed_high));
        CopyMatrix(&p->matrix, at);
        ScaleMatrix(&p->matrix, at, emitter->scale * scale);
        if (direction->y < 0.95f)
            UnitCross(&p->axis, &D_00261B08, direction);
        else
            UnitCross(&p->axis, (Vec3 *)&p->matrix.forward, direction);
        p->spin = RandRange(settings->spin_low, settings->spin_high);
        p->life = RandInt(settings->life_low, settings->life_high);
    }
}
