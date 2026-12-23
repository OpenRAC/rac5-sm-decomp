/* RAC5 role
 * Symbol: func_0EA6D8
 * Name: StartDriftingParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Requests a particle record and does nothing when none is free.
 *   It stores the position, the first color and size, a random rotation as
 *   sine and cosine, and the motion: velocity, drift in x and z, speeds,
 *   damping, the start and end of size and color, the wave values, a time of 0
 *   and a step of one thirtieth of the life. The callback func_0EA910 updates
 *   it.
 * Evidence: func_095810 returns a cleared record or zero and func_0EA910
 *   reads the same motion fields. LEVEL_03:0x197638 uses it for steam. The
 *   names of the wave values follow from the sine in the update.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0EA6D8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0EA6D8 */
/* LEVEL_03.REL:0x0E8F98 -- starts a drifting sprite particle: random turn, position, two motions, size and color ranges. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec3 velocity;
    Vec2 drift;
    float time;
    float rate;
    float speed;
    float drift_speed;
    float damping;
    float start_size;
    float end_size;
    unsigned int start_color;
    unsigned int end_color;
    float wave_height;
    float wave_rate;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    int pad04;
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

typedef struct {
    unsigned short id;
    unsigned short pad02;
} Texture;

extern Texture D_002AD6C0[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_095810(int kind, int mode, unsigned short id, int flag, int unused);
extern void func_0EA910(Particle *particle);

static inline float RandomRange(float base, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + base;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetAngle(Particle *particle, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    particle->sine = s;
    particle->cosine = c;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_0EA6D8(int blend, Vec3 *position, Vec3 *velocity, Vec3 *drift, float speed, float drift_speed, float start_size, float end_size, unsigned int start_color, unsigned int end_color, float life, float damping, float wave_height, float wave_rate, int texture, int mode)
{
    Particle *particle = func_095810(blend, mode, D_002AD6C0[texture].id, 0, 0);
    Motion *motion;

    if (particle == 0)
        return;
    motion = &particle->motion;
    particle->update = func_0EA910;
    particle->color = start_color;
    particle->size = start_size;
    SetAngle(particle, RandomRange(-3.1415927410125732f, 6.2831854820251465f));
    Copy(&particle->position, position);
    Copy(&motion->velocity, velocity);
    particle->motion.drift.x = drift->x;
    particle->motion.drift.z = drift->z;
    motion->time = 0.0f;
    motion->rate = 0.033333335f / life;
    motion->speed = speed;
    motion->drift_speed = drift_speed;
    motion->damping = damping;
    motion->start_size = start_size;
    motion->end_size = end_size;
    motion->start_color = start_color;
    motion->end_color = end_color;
    motion->wave_height = wave_height;
    motion->wave_rate = wave_rate;
}
