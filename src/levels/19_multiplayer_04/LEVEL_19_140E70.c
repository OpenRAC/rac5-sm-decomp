/* RAC5 role
 * Symbol: func_140E70
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Emits a number of particles from a cone emitter. It asks the
 *   particle pool for room until all are placed or none is left. Each particle
 *   gets a random start distance, size, life, speed and brightness between the
 *   limits of the settings and a random direction around the emitter axis.
 *   Position, velocity, packed color, settings pointer and the caller's value
 *   are stored, and the remaining life starts lower for later particles by the
 *   given age step.
 * Evidence: func_088678 is the accepted PAR_Emit, which returns the records
 *   and writes how many were granted; func_101C90 builds the direction from a
 *   cosine and an angle. Random values come from one rand call continued by a
 *   multiplicative generator in floating point. No caller was found, so the
 *   meaning of the last argument is open.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x140E70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x140E70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float size_min_00;
    float size_max_04;
    float life_min_08;
    float life_max_0C;
    float speed_min_10;
    float speed_max_14;
    float shade_min_18;
    float shade_max_1C;
    char pad_20[8];
    unsigned int color_28;
} Settings;

typedef struct {
    Vec3 pos_00;
    float distance_min_0C;
    float distance_max_10;
    Vec3 axis_14;
    float cosine_min_20;
    Settings *settings_24;
} Cone;

typedef struct {
    float life_00;
    float rate_04;
    Vec3 pos_08;
    Vec3 vel_14;
    unsigned int color_20;
    float size_24;
    Settings *settings_28;
    int user_2C;
} Particle;

extern int rand(void);
extern Particle *func_088678(int *granted, int emitter, int count);
extern void func_101C90(Vec3 *out, Vec3 *axis, float cosine, float angle);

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

void func_140E70(int emitter, Cone *cone, int count, float age, float age_step, int user)
{
    Settings *s = cone->settings_24;
    float distance_min = cone->distance_min_0C;
    float distance_scale = (cone->distance_max_10 - distance_min) * 4.656613e-10f;
    float size_min = s->size_min_00;
    float size_scale = (s->size_max_04 - size_min) * 4.656613e-10f;
    float life_min = s->life_min_08;
    float life_scale = (s->life_max_0C - life_min) * 4.656613e-10f;
    float speed_min = s->speed_min_10;
    float speed_scale = (s->speed_max_14 - speed_min) * 4.656613e-10f;
    float shade_min = s->shade_min_18;
    float shade_scale = (s->shade_max_1C - shade_min) * 4.656613e-10f;
    float cosine_min = cone->cosine_min_20;
    float cosine_scale = (1.0f - cosine_min) * 4.656613e-10f;
    float red = s->color_28 & 0xFF;
    float green = (s->color_28 >> 8) & 0xFF;
    float blue = (s->color_28 >> 16) & 0xFF;
    unsigned int alpha = s->color_28 >> 24;
    float time = age;
    float x = cone->pos_00.x;
    float y = cone->pos_00.y;
    float z = cone->pos_00.z;
    float seed = rand();
    float size_sample;
    float life_sample;
    float speed_sample;
    float shade_sample;
    float cosine_sample;
    float angle_sample;
    float distance;
    float size;
    float life;
    float speed;
    float shade;
    float cosine;
    float angle;
    float rate;
    float dx;
    float dy;
    float dz;
    float vx;
    float vy;
    float vz;
    Vec3 dir;
    int granted;
    Particle *p;
    Particle *end;

    do {
        p = func_088678(&granted, emitter, count);
        if (granted == 0) {
            return;
        }
        end = p + granted;
        for (; p != end; p++) {
            distance = distance_min + distance_scale * seed;
            size_sample = NextRandom(seed);
            size = size_min + size_scale * size_sample;
            life_sample = NextRandom(size_sample);
            life = life_min + life_scale * life_sample;
            speed_sample = NextRandom(life_sample);
            speed = speed_min + speed_scale * speed_sample;
            shade_sample = NextRandom(speed_sample);
            shade = shade_min + shade_scale * shade_sample;
            cosine_sample = NextRandom(shade_sample);
            cosine = cosine_min + cosine_scale * cosine_sample;
            angle_sample = NextRandom(cosine_sample);
            angle = angle_sample * 2.9258362e-9f + -3.1415927f;
            func_101C90(&dir, &cone->axis_14, cosine, angle);
            dx = dir.x;
            dy = dir.y;
            dz = dir.z;
            rate = 1.0f / life;
            vx = dx * speed;
            vy = dy * speed;
            vz = dz * speed;
            p->pos_08.x = x + dx * distance;
            p->pos_08.y = y + dy * distance;
            p->pos_08.z = z + dz * distance;
            SetVec(&p->vel_14, vx, vy, vz);
            p->life_00 = 1.0f - time * rate;
            p->rate_04 = rate;
            p->size_24 = size;
            p->settings_28 = s;
            p->user_2C = user;
            p->color_20 = (alpha << 24) | ((int)(shade * blue) << 16) | ((int)(shade * green) << 8) | (int)(shade * red);
            time += age_step;
            seed = angle_sample;
        }
        count -= granted;
    } while (count > 0);
}
