/* RAC5 role
 * Symbol: func_1036C8
 * Name: EmitShipExhaustSprites
 * Kind: descriptive
 * Subsystem: Particles / Ship exhaust
 * Confidence: high
 * Behavior: Emits the bouncing sprites of one emitter setting. It works only
 *   when the wait counter of the setting is zero, then it restarts the counter
 *   and emits the wanted number times the amount of the setting. Each new
 *   particle gets a random place around the origin, a velocity along the emit
 *   direction with a random speed, and random sizes, colors, life, angle and
 *   spin between the limits of the setting. With a matrix the place and the
 *   velocity are turned into the world and the particle is moved ahead by its
 *   share of the frame. The counter goes down on every call.
 * Evidence: The accepted caller RatchetShipExhaust_EmitParticles stores the
 *   joint matrix in the 0x80-byte setting record of D_001D76F0 and calls this
 *   function once per joint. The 0x44-byte particle record is the one that
 *   LEVEL_01_10CF78 steps and draws. The fifth parameter is passed as zero and
 *   never read.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1036C8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1036C8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Vec3 pos;
    Vec3 velocity;
    float time;
    float rate;
    float angle;
    float spin;
    float start_size;
    float end_size;
    unsigned int start_color;
    unsigned int end_color;
    float lift;
    float floor;
    float bounce;
} Particle;

typedef struct {
    Vec3 origin;
    Vec3 spread;
    Vec3 direction;
    float speed_min;
    float speed_max;
    float start_size_min;
    float start_size_max;
    float end_size_min;
    float end_size_max;
    unsigned int start_color_a;
    unsigned int start_color_b;
    unsigned int end_color_a;
    unsigned int end_color_b;
    float life_min;
    float life_max;
    int period;
    unsigned int amount;
    int wait;
    float spin_min;
    float spin_max;
    Matrix *matrix;
    float lift;
    float bounce;
    char pad_74[0xC];
} EmitterSettings;

extern EmitterSettings D_001D76F0[];

extern int rand(void);
extern float sqrtf(float x);
extern Particle *func_090580(int *count, int emitter, int wanted);
extern void func_103260(Vec3 *out, Vec3 *range);
extern void func_11B8D8(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_11BA10(Vec3 *out, Matrix *matrix, Vec3 *in);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ float RandomTo(float limit)
{
    return Random() * limit;
}

static __inline__ unsigned int MixColors(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int c0 = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int c1 = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int c2 = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int c3 = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
}

void func_1036C8(int emitter, int index, int wanted, float start, float unused, float floor)
{
    EmitterSettings *settings = &D_001D76F0[index];

    if (settings->wait == 0) {
        float lead = start;
        float step;
        int granted;
        Particle *first;
        Particle *particle;
        Particle *end;

        settings->wait = settings->period;
        wanted *= settings->amount;
        step = 1.0f / settings->amount;
        while (wanted != 0) {
            first = func_090580(&granted, emitter, wanted);
            if (granted == 0)
                break;
            end = first + granted;
            for (particle = first; particle != end; particle++) {
                Vec3 offset;
                float speed;

                func_103260(&offset, &settings->spread);
                Add(&particle->pos, &offset, &settings->origin);
                speed = RandomRange(settings->speed_min, settings->speed_max) * 0.033333335f;
                Scale(&particle->velocity, &settings->direction, speed / Length(&settings->direction));
                if (settings->matrix) {
                    func_11BA10(&particle->pos, settings->matrix, &particle->pos);
                    func_11B8D8(&particle->velocity, settings->matrix, &particle->velocity);
                    AddScaled(&particle->pos, &particle->velocity, lead / speed);
                }
                particle->start_size = RandomRange(settings->start_size_min, settings->start_size_max);
                particle->end_size = RandomRange(settings->end_size_min, settings->end_size_max);
                particle->start_color = MixColors(settings->start_color_a, settings->start_color_b, (float)rand() * 4.6566123e-10f);
                particle->end_color = MixColors(settings->end_color_a, settings->end_color_b, (float)rand() * 4.6566123e-10f);
                particle->rate = 1.0f / (RandomRange(settings->life_min, settings->life_max) * 30.0f);
                particle->angle = RandomTo(6.2831855f);
                particle->spin = RandomRange(settings->spin_min, settings->spin_max) * 3.1415927f / 180.0f * 0.033333335f;
                particle->time = 0.0f;
                particle->lift = settings->lift;
                particle->floor = floor;
                particle->bounce = settings->bounce;
                lead += step;
            }
            wanted -= granted;
        }
    }
    settings->wait--;
}
