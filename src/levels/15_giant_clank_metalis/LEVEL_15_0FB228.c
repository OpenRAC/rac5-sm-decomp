/* RAC5 role
 * Symbol: func_0FB228
 * Name: EmitParticleBurst
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Reads the position, the distance range and the look of the
 *   burst, seeds a random sequence, and requests particles from the pool until
 *   the count is reached or the pool gives none. Each particle starts with age
 *   0, one over a random lifetime as its rate, a random size and one of 64
 *   start frames. Its position is a random distance along a random direction
 *   from the burst point, and its velocity is a random speed along the same
 *   direction. The last two arguments, the time of the first emission and the
 *   interval, are not read.
 * Evidence: func_07B5A8 is the particle allocation of the level code and
 *   returns how many it granted. The direction comes from a random height
 *   between -1 and 1 and a random angle, which gives an even spread over the
 *   sphere. The purpose of the tag stored in each particle is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FB228, LEVEL_21.REL + 0x0FB228; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FB228 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Look {
    float sizeMin;
    float sizeMax;
    float lifeMin;
    float lifeMax;
    float speedMin;
    float speedMax;
    unsigned int color;
} Look;

typedef struct Burst {
    float x;
    float y;
    float z;
    float radiusMin;
    float radiusMax;
    Look *look;
    int tag;
} Burst;

typedef struct Particle {
    float age;
    float rate;
    Vec3 pos;
    Vec3 vel;
    float size;
    unsigned int color;
    unsigned char frame;
    char pad29[3];
    int tag;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *got, int pool, int count);

static __inline__ float Next(float x)
{
    float f;

    f = (float)(int)(x * 7.826379e-06f);
    return fabsf((x - f * 127773.0f) * 16807.0f - f * 2836.0f);
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Sine(float angle, float c)
{
    float s;

    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    return s;
}

void func_0FB228(int pool, Burst *b, int count, float age, float interval)
{
    int got;
    float radiusMin;
    float radiusScale;
    float sizeMin;
    float sizeScale;
    float lifeMin;
    float lifeScale;
    float speedMin;
    float speedScale;
    float x;
    float y;
    float z;
    unsigned int color;
    int tag;
    float seed;
    float radius;
    float size;
    float life;
    float speed;
    float up;
    float angle;
    float frame;
    float c;
    float s;
    float q;
    float ax;
    float ay;
    float r;
    Particle *p;
    Particle *cur;
    Particle *end;
    Look *look;

    radiusMin = b->radiusMin;
    radiusScale = (b->radiusMax - radiusMin) * 4.6566129e-10f;
    look = b->look;
    sizeMin = look->sizeMin;
    sizeScale = (look->sizeMax - sizeMin) * 4.6566129e-10f;
    lifeMin = look->lifeMin;
    lifeScale = (look->lifeMax - lifeMin) * 4.6566129e-10f;
    speedMin = look->speedMin;
    speedScale = (look->speedMax - speedMin) * 4.6566129e-10f;
    color = look->color;
    tag = b->tag;
    x = b->x;
    y = b->y;
    z = b->z;
    seed = (float)rand();
    while (count > 0) {
        p = func_07B5A8(&got, pool, count);
        if (got == 0)
            break;
        end = p + got;
        for (cur = p; cur != end; cur++) {
            radius = radiusMin + radiusScale * seed;
            r = Next(seed);
            size = sizeMin + sizeScale * r;
            r = Next(r);
            life = lifeMin + lifeScale * r;
            r = Next(r);
            speed = speedMin + speedScale * r;
            r = Next(r);
            up = r * 9.3132257e-10f + -1.0f;
            r = Next(r);
            angle = r * 2.9258362e-09f + -3.1415927f;
            r = Next(r);
            frame = (float)((int)(r * 2.9802322e-08f) & 0x3F);
            seed = r;
            c = cosf(angle);
            s = Sine(angle, c);
            q = Sqrt(1.0f - up * up);
            ax = c * q;
            ay = s * q;
            cur->age = 0.0f;
            cur->rate = 1.0f / life;
            Set(&cur->pos, x + ax * radius, y + ay * radius, z + up * radius);
            Set(&cur->vel, ax * speed, ay * speed, up * speed);
            cur->size = size;
            cur->color = color;
            cur->frame = (int)frame;
            cur->tag = tag;
        }
        count -= got;
    }
}
