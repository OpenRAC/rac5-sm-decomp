/* USA LEVEL_01.REL 0x0E8600, retained for matching review.
 * The division-padding profile links 404 of 412 bytes and first differs at +0x70.
 * Recover the two live subrecord addresses and final component store order.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Particle Particle;

struct Particle {
    void (*update)(Particle *);
    unsigned int reserved_04;
    unsigned int color;
    Vec3 origin;
    float height;
    float sin_angle, cos_angle;
    Vec3 velocity;
    Vec3 target;
    unsigned int mode;
};

typedef struct {
    unsigned short kind;
    unsigned short reserved_02;
} ParticleKind;

extern ParticleKind D_00297DC0[];
extern Particle *func_093988(int count, int pool, int kind, int mode, int allocate);
extern void func_0E87A0(Particle *particle);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);

void func_0E8600(int count, const Vec3 *origin, const Vec3 *target,
                 float velocity_z, float velocity_x, float height,
                 unsigned int mode, unsigned int color, int pool, int kind)
{
    Particle *particle = func_093988(count, pool, D_00297DC0[kind].kind, 0, 1);

    if (particle != 0) {
        float angle;
        float cosine;
        float sine;

        particle->height = height;
        particle->color = color;
        particle->update = func_0E87A0;
        angle = (float)rand() * 4.656612873077393e-10f * 6.2831855f + (-3.1415927f);
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f) {
            sine = -sine;
        }
        particle->sin_angle = sine;
        particle->cos_angle = cosine;
        particle->origin.x = origin->x;
        particle->origin.y = origin->y;
        particle->origin.z = origin->z;
        particle->velocity.y = 0.0f;
        particle->velocity.x = velocity_x;
        particle->velocity.z = velocity_z;
        particle->target.x = target->x;
        particle->target.y = target->y;
        particle->target.z = target->z;
        particle->mode = mode;
    }
}
