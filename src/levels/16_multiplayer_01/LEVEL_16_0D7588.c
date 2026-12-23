/* RAC5 role
 * Symbol: func_0D7588
 * Name: SpawnTurnedParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Asks the particle cache for a record with a texture from
 *   D_0024E240 and returns when there is none. Otherwise it stores the size,
 *   the color and func_0D7728 as update callback, the sine and cosine of a
 *   random angle between -pi and pi, the start position, a speed on two axes,
 *   a target point and a mode. Returns nothing.
 * Evidence: func_084BE0 is the accepted routine that returns a particle
 *   record or 0, and func_0D7728 is the accepted particle update callback.
 *   LEVEL_01:0x0E8520 calls this function with values from its emitter
 *   settings. The meaning of the target point and of the mode is not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0D7588; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0D7588 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    Vec3 target;
    int mode;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    int pad_04;
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

typedef struct {
    unsigned short texture;
    unsigned short pad_02;
} ParticleKind;

extern ParticleKind D_0024E240[];

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern Particle *func_084BE0(int kind, int mode, int texture, int flag, int unused);
extern void func_0D7728(Particle *particle);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * (1.0f / 2147483648.0f) * range + low;
}

static inline void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline void SetAngle(Particle *particle, float angle)
{
    float cosine = cosf(angle);

    particle->sine = SineOf(angle, cosine);
    particle->cosine = cosine;
}

static inline void SetMotion(Motion *motion, float speed_x, float speed_z, const Vec3 *target, int mode)
{
    motion->velocity.y = 0.0f;
    motion->velocity.x = speed_x;
    motion->velocity.z = speed_z;
    Copy(&motion->target, target);
    motion->mode = mode;
}

void func_0D7588(int layer, const Vec3 *position, const Vec3 *target, float speed_z, float speed_x, float size,
                 int mode, unsigned int color, int pool, int kind)
{
    Particle *particle = func_084BE0(layer, pool, D_0024E240[kind].texture, 0, 1);

    if (particle != 0) {
        particle->size = size;
        particle->color = color;
        particle->update = func_0D7728;
        SetAngle(particle, RandomRange(-3.1415927f, 3.1415927f));
        particle->position.x = position->x;
        particle->position.y = position->y;
        particle->position.z = position->z;
        SetMotion(&particle->motion, speed_x, speed_z, target, mode);
    }
}
