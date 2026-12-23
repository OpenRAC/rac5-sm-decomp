/* RAC5 role
 * Symbol: func_0DDF38
 * Name: CreateConvergingParticle
 * Kind: descriptive
 * Subsystem: Particles / Radial
 * Confidence: high
 * Behavior: Creates one particle with the texture of a given slot. The
 *   particle starts at a random point on a sphere around the center and gets
 *   the velocity that brings it to the center within one over the given speed
 *   seconds. The start and end color, the size, the sine and cosine of a turn
 *   angle and the step of the color blend are stored for the update routine.
 *   When no particle is available nothing happens.
 * Evidence: func_093CF8 returns a particle of a kind, mode and texture, and
 *   func_0DE260, which is stored as the update routine, moves the particle,
 *   turns its axis and blends the two colors until the lifetime is over. The
 *   use of the value at 0x1C of the motion record is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0DDF38; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0DDF38 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 velocity;
    float age;
    float lifetime;
    unsigned int from;
    unsigned int to;
    float field_1C;
    float sine;
    float cosine;
    float blend;
    float step;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    unsigned int field_04;
    unsigned int color;
    Vec3 position;
    float size;
    float axis_x;
    float axis_y;
    Motion motion;
} Particle;

typedef struct {
    unsigned short id;
    unsigned short pad02;
} TextureSlot;

extern TextureSlot D_002A11C0[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_093CF8(int kind, int mode, unsigned short id, int flag, int unused);
extern void func_0DE260(Particle *particle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float sine;
    float cosine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    SinCos(angle, &sine, &cosine);
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void Scale(Vec3 *v, float amount)
{
    v->x *= amount;
    v->y *= amount;
    v->z *= amount;
}

static __inline__ void Add(Vec3 *v, const Vec3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void func_0DDF38(int kind, const Vec3 *center, unsigned int from, unsigned int to, int texture, float radius, float speed, float size, float field_1C, float angle)
{
    Particle *particle = func_093CF8(kind, 1, D_002A11C0[texture].id, 0, 0);
    Motion *motion;

    if (particle != 0) {
        particle->size = size;
        particle->color = from;
        particle->update = func_0DE260;
        RandomDirection(&particle->position);
        Scale(&particle->position, radius);
        Add(&particle->position, center);
        motion = &particle->motion;
        motion->from = from;
        motion->to = to;
        motion->field_1C = field_1C;
        motion->age = 0.0f;
        motion->lifetime = 1.0f / speed;
        SinCos(angle, &motion->sine, &motion->cosine);
        Subtract(&motion->velocity, center, &particle->position);
        Scale(&motion->velocity, speed);
        motion->blend = 0.0f;
        motion->step = 0.03333333507180214f / motion->lifetime;
    }
}
