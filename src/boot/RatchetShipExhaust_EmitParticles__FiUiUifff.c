/* RAC5 role
 * Symbol: RatchetShipExhaust_EmitParticles__FiUiUifff
 * Name: RatchetShipExhaust_EmitParticles
 * Kind: recovered
 * Subsystem: Particles / Exhaust
 * Confidence: high
 * Behavior: Emits the exhaust particles of one engine of the ship when the
 *   engine's countdown has run out, then restarts the countdown. Each particle
 *   gets a random position around the engine, a velocity of random speed along
 *   its direction, and random sizes and colors for its start and its end,
 *   random life and spin from the ranges in the engine settings, and the
 *   ground height of the caller. With a joint matrix set, position and
 *   velocity are transformed and the start is moved forward so that the
 *   particles of one call are spread evenly. The countdown goes down by one on
 *   every call.
 * Evidence: The boot symbol table names this address, EmitParticles variants
 *   call it, and EngineParts holds the settings records of 128 bytes.
 *   PAR_Emit__FPiii hands out the 68-byte particles. The fifth parameter is
 *   not read. The update function func_01E6F050 compares the height of a
 *   particle with the ground height, scales the speed after a bounce by the
 *   bounce factor and moves the drawn particle toward the camera by pull.
 * Scope: SCUS_976.15, BOOT 0x01E6E748, one placement
 */

/* USA boot 0x01E6E748, 2312 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    VEC3 position;
    VEC3 spread;
    VEC3 direction;
    float speed_min;
    float speed_max;
    float size_min;
    float size_max;
    float size_end_min;
    float size_end_max;
    unsigned int color_from;
    unsigned int color_to;
    unsigned int color_end_from;
    unsigned int color_end_to;
    float life_min;
    float life_max;
    int interval;
    unsigned int amount;
    int countdown;
    float spin_min;
    float spin_max;
    const MATRIX4 *joint;
    float pull;
    float bounce;
    int pad74[3];
} EnginePart;

typedef struct {
    VEC3 pos;
    VEC3 velocity;
    int age;
    float rate;
    float turn;
    float spin;
    float size;
    float size_end;
    unsigned int color;
    unsigned int color_end;
    float pull;
    float ground;
    float bounce;
} Particle;

extern EnginePart EngineParts[];

extern int rand(void);
extern float sqrtf(float);
extern void *PAR_Emit__FPiii(void *emitted, int group, int request);
extern void func_01E6E2E0(VEC3 *out, const VEC3 *range);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);

static inline float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomUpTo(float limit)
{
    return RandomFloat() * limit;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (from & 0xFF) * s + (to & 0xFF) * t;
    int g = ((from >> 8) & 0xFF) * s + ((to >> 8) & 0xFF) * t;
    int b = ((from >> 16) & 0xFF) * s + ((to >> 16) & 0xFF) * t;
    int a = ((from >> 24) & 0xFF) * s + ((to >> 24) & 0xFF) * t;

    return (a << 24) | (b << 16) | (g << 8) | r;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Length(const VEC3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Add(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(VEC3 *d, const VEC3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static inline void AddScaled(VEC3 *d, const VEC3 *a, const VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void RatchetShipExhaust_EmitParticles__FiUiUifff(int group, unsigned int engine, unsigned int count, float offset, float interval, float ground)
{
    EnginePart *part = &EngineParts[engine];
    int emitted;

    if (part->countdown == 0) {
        float along = offset;
        float step;

        part->countdown = part->interval;
        count *= part->amount;
        step = 1.0f / part->amount;
        while (count != 0) {
            Particle *particles = PAR_Emit__FPiii(&emitted, group, count);
            Particle *end;
            Particle *p;

            if (emitted == 0)
                break;
            end = particles + emitted;
            for (p = particles; p != end; p++) {
                VEC3 random;
                float speed;

                func_01E6E2E0(&random, &part->spread);
                Add(&p->pos, &random, &part->position);
                speed = RandomRange(part->speed_min, part->speed_max) * 0.03333333507180214f;
                Scale(&p->velocity, &part->direction, speed / Length(&part->direction));
                if (part->joint != 0) {
                    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, part->joint, &p->pos);
                    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&p->velocity, part->joint, &p->velocity);
                    AddScaled(&p->pos, &p->pos, &p->velocity, along / speed);
                }
                p->size = RandomRange(part->size_min, part->size_max) * 0.5f;
                p->size_end = RandomRange(part->size_end_min, part->size_end_max);
                p->color = BlendColor(part->color_from, part->color_to, rand() * 4.6566123179658803e-10f);
                p->color_end = BlendColor(part->color_end_from, part->color_end_to, rand() * 4.6566123179658803e-10f);
                p->rate = 1.0f / (RandomRange(part->life_min, part->life_max) * 0.44999998807907104f * 30.0f);
                p->turn = RandomUpTo(6.2831854820251465f);
                p->spin = RandomRange(part->spin_min, part->spin_max) * 3.1415927410125732f / 180.0f * 0.03333333507180214f;
                p->age = 0;
                p->pull = part->pull;
                p->ground = ground;
                p->bounce = part->bounce;
                along += step;
            }
            count -= emitted;
        }
    }
    part->countdown--;
}
