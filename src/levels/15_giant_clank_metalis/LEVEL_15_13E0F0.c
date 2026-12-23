/* RAC5 role
 * Symbol: func_13E0F0
 * Name: EmitSegmentParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits up to the requested number of particles along a line
 *   between two anchors, walking the line parameter by a fixed step. Each
 *   particle gets a random size, life, speed and brightness from a generator
 *   seeded once, a random offset from the line and a direction from the
 *   interpolated normals; its start point is placed ahead by the whole path
 *   and its velocity points back, and the color is the scaled color of the
 *   settings. It stops when the pool grants no more records.
 * Evidence: func_07B5E0 grants a run of 40-byte records, rand gives the seed
 *   and the 16807 minimal random step advances it; the caller passes pairs of
 *   a minimum and a step for offset, size, life and speed. The effect that
 *   owns the settings is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13E0F0, LEVEL_21.REL + 0x13E0F0; 14
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13E0F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 normal;
} Anchor;

typedef struct {
    Anchor *from;
    Anchor *to;
} Segment;

typedef struct {
    float shade_min;
    float pad04;
    unsigned int color;
    float shade_step;
} Shade;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
} Particle;

extern int rand(void);
extern float sqrtf(float x);
extern Particle *func_07B5E0(int *granted, void *pool, int count);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float NextRandom(float seed)
{
    float quotient = (int)(seed * 7.826379e-6f);

    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ void SetVec(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_13E0F0(void *pool, int count, float start, float time_step, Segment *segment, Shade *settings, float offset_min,
                 float offset_step, float size_min, float size_step, float life_min, float life_step, float speed_min,
                 float speed_step)
{
    float shade_min = settings->shade_min;
    float shade_step = settings->shade_step;
    float red = settings->color & 0xFF;
    float green = (settings->color >> 8) & 0xFF;
    float blue = (settings->color >> 16) & 0xFF;
    unsigned int alpha = settings->color >> 24;
    float time = start;
    float x = segment->from->position.x;
    float y = segment->from->position.y;
    float z = segment->from->position.z;
    float dx = segment->to->position.x - x;
    float dy = segment->to->position.y - y;
    float dz = segment->to->position.z - z;
    float nx = segment->from->normal.x;
    float ny = segment->from->normal.y;
    float nz = segment->from->normal.z;
    float dnx = segment->to->normal.x - nx;
    float dny = segment->to->normal.y - ny;
    float dnz = segment->to->normal.z - nz;
    float seed = rand();
    int granted;

    while (count > 0) {
        Particle *first = func_07B5E0(&granted, pool, count);
        Particle *p;
        Particle *end;

        if (granted == 0)
            break;
        end = first + granted;
        for (p = first; p != end; p++) {
            float ax = nx + dnx * time;
            float ay = ny + dny * time;
            float az = nz + dnz * time;
            float square = ax * ax + ay * ay + az * az;
            float ux, uy, uz, ox, oy, oz, size, life, speed, shade, rate, mx, my, mz, px, py, pz;
            float seed_y = NextRandom(seed);
            float seed_z = NextRandom(seed_y);
            float seed_size = NextRandom(seed_z);
            float seed_life = NextRandom(seed_size);
            float seed_speed = NextRandom(seed_life);
            float seed_shade = NextRandom(seed_speed);

            ox = offset_min + offset_step * seed;
            oy = offset_min + offset_step * seed_y;
            oz = offset_min + offset_step * seed_z;
            size = size_min + size_step * seed_size;
            life = life_min + life_step * seed_life;
            speed = speed_min + speed_step * seed_speed;
            shade = shade_min + shade_step * seed_shade;
            seed = seed_shade;
            if (square > 2.384185791015625e-07f) {
                float scale = 1.0f / Sqrt(square);

                ux = ax * scale;
                uy = ay * scale;
                uz = az * scale;
            } else {
                ux = nx;
                uy = ny;
                uz = nz;
            }
            p->size = size;
            rate = 1.0f / life;
            p->rate = rate;
            px = x + ox + dx * time;
            py = y + oy + dy * time;
            pz = z + oz + dz * time;
            mx = (ux * speed + dx) * life;
            my = (uy * speed + dy) * life;
            mz = (uz * speed + dz) * life;
            p->position.x = px + mx;
            p->position.y = py + my;
            p->position.z = pz + mz;
            SetVec(&p->velocity, -mx, -my, -mz);
            p->age = 1.0f - (1.0f - time) * rate;
            p->color = (alpha << 24) | ((int)(shade * blue) << 16) | ((int)(shade * green) << 8) | (int)(shade * red);
            time += time_step;
        }
        count -= granted;
    }
}
