/* USA LEVEL_08.REL 0x2034E8.
 * Profile pinned linked 888/880 bytes.
 * 197 differing words, starting at +0x0.
 * Next trial. Recover the surviving random samples across the first allocator
 * call and validate the args against the two callers before revising loop
 * lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0C[0xC];
    float speed_min, speed_max;
    float size_min, size_max;
    int life_min, life_max;
} ParticleRange;

typedef struct {
    char pad48[0x48];
    float scale;
    char padEC[0xA0];
    ParticleRange *range;
} ParticlePool;

typedef struct {
    float matrix[16];
    Vec3 velocity;
    int lifetime;
    Vec3 tangent;
    float size;
} Particle;

extern Vec3 D_00261B08;
extern Particle *func_0AA518(int *status, ParticlePool *pool, int count);
extern void func_13A0E0(float *out, int unused, float *in, float x, float y, float z);
extern int rand(void);
extern float sqrtf(float);

static inline float random_range(float lo, float hi)
{
    float span = hi - lo;
    return lo + span * ((float)rand() * 4.6566128730773926e-10f);
}

static inline void copy_row(float *out, const float *row)
{
    out[0] = row[0];
    out[1] = row[1];
    out[2] = row[2];
    out[3] = row[3];
}

void func_2034E8(ParticlePool *pool, float *matrix, Vec3 *direction, float scale)
{
    int count;
    Particle *particle = func_0AA518(&count, pool, 1);

    if (count) {
        ParticleRange *range = pool->range;
        float speed = random_range(range->speed_min, range->speed_max);
        Vec3 *tangent = &particle->tangent;
        float z, y2, length2;
        int life, delta;

        particle->velocity.x = speed * direction->x;
        particle->velocity.y = speed * direction->y;
        particle->velocity.z = speed * direction->z;
        copy_row(particle->matrix + 8, matrix + 8);
        copy_row(particle->matrix, matrix);
        copy_row(particle->matrix + 4, matrix + 4);
        copy_row(particle->matrix + 12, matrix + 12);
        scale *= pool->scale;
        func_13A0E0(particle->matrix, 0, matrix, scale, scale, scale);

        if (direction->y < 0.95f) {
            float y;
            tangent->x = D_00261B08.y * direction->z - D_00261B08.z * direction->y;
            y = D_00261B08.z * direction->x - D_00261B08.x * direction->z;
            tangent->y = y;
            y2 = y * y;
            z = D_00261B08.x * direction->y - D_00261B08.y * direction->x;
        } else {
            float *basis = particle->matrix + 8;
            float y;
            tangent->x = basis[1] * direction->z - basis[2] * direction->y;
            y = basis[2] * direction->x - basis[0] * direction->z;
            tangent->y = y;
            y2 = y * y;
            z = basis[0] * direction->y - basis[1] * direction->x;
        }
        tangent->z = z;
        length2 = tangent->x * tangent->x + y2 + z * z;
        if (!(length2 < 2.384185791015625e-7f)) {
            float inverse = 1.0f / sqrtf(length2);
            tangent->x *= inverse;
            tangent->y *= inverse;
            tangent->z *= inverse;
        }

        particle->size = random_range(range->size_min, range->size_max);
        life = range->life_min;
        delta = range->life_max - life;
        if (delta != 0) {
            life += rand() % delta;
        }
        particle->lifetime = life;
    }
}
