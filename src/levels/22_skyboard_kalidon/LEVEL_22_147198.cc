/* RAC5 role
 * Symbol: func_147198
 * Name: EmitTrailParticles
 * Kind: descriptive
 * Subsystem: Effects / Trail particles
 * Confidence: high
 * Behavior: Emits the requested number of trail particles in batches. Each
 *   particle gets the emitter and its settings, takes a random or the first
 *   point of the emitter as its start and the following point as its target,
 *   both moved by their anchor objects. It heads toward the target, turned by
 *   a random signed angle and a random tilt, is shifted along that direction,
 *   copies the start into its six history points and gets its speed, fade,
 *   width, life step and six fading values.
 * Evidence: func_088318 is the engine call PAR_Emit that returns a batch and
 *   writes its count, and the batch is walked in steps of 0xF0 bytes.
 *   func_146010 fills the look of the particle from the settings, func_0FD3B8
 *   rotates a vector around an axis and func_14A630 converts a float to
 *   unsigned. The two constant vectors D_00175308 and D_00175328 are the y and
 *   x axes, used to build the rotation axis.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x147198; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x147198 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Anchor;

typedef struct {
    char pad00[0x90];
    float fade;
    float width;
    float life;
} Settings;

typedef struct {
    Vec3 *points;
    Anchor **anchors;
    unsigned int count;
    float offset_low;
    float offset_high;
    float turn_low;
    float turn_high;
    float speed_low;
    float speed_high;
    float tilt_low;
    float tilt_high;
    unsigned char random_point;
    char pad2D[0x0B];
    Settings *settings;
} Emitter;

typedef struct {
    Vec3 history[6];
    Vec3 target;
    Vec3 direction;
    char pad60[0x48];
    unsigned int history_fade[6];
    float fade;
    int width;
    unsigned int life_step;
    char padCC[8];
    unsigned int next;
    char padD8[8];
    Settings *settings;
    Emitter *emitter;
    char padE8[8];
} Particle;

extern "C" {
extern const Vec3 D_00175308;
extern const Vec3 D_00175328;

extern int rand(void);
extern float sqrtf(float x);
extern Particle *func_088318(int *emitted, int index, int count);
extern void func_0FD3B8(Vec3 *out, const Vec3 *in, const Vec3 *axis, float angle);
extern void func_146010(Particle *particle, const Settings *settings);
extern unsigned int func_14A630(float x);

}

inline float Random(float range)
{
    return range * (rand() * 4.656612873077393e-10f);
}

inline float RandomRange(float low, float high)
{
    return low + Random(high - low);
}

inline int RandomIndex(int count)
{
    if (count == 0)
        return 0;
    return rand() % count;
}

inline float RandomSign()
{
    return RandomIndex(2) * 2.0f + -1.0f;
}

inline float RandomSigned(float low, float high)
{
    return (low + Random(high - low)) * RandomSign();
}

inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

inline void Add(Vec3 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void AddScaled(Vec3 *v, const Vec3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-7f))
        Scale(v, 1.0f / sqrtf(square));
}

inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline bool IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 1e-05f;
}

inline bool IsSame(const Vec3 *a, const Vec3 *b)
{
    return IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
}

inline const float &Clamp(const float &value, const float &low, const float &high)
{
    const float *result = &value;

    if (value < low)
        result = &low;
    else if (high < value)
        result = &high;
    return *result;
}

inline Settings *&GetSettings(Particle *particle)
{
    return particle->settings;
}

extern "C" void func_147198(int index, Emitter *emitter, int count)
{
    while (count > 0) {
        int emitted;
        Particle *first = func_088318(&emitted, index, count);
        Particle *particle;
        Particle *end;

        if (emitted == 0)
            break;
        end = first + emitted;
        for (particle = first; particle != end; particle++) {
            Vec3 axis;
            Vec3 direction;
            float speed;
            float turn;
            float tilt;
            float offset;
            unsigned int point;
            unsigned int *fades;
            unsigned int *fade;
            unsigned char i;

            func_146010(particle, emitter->settings);
            particle->settings = emitter->settings;
            particle->emitter = emitter;
            speed = RandomRange(emitter->speed_low, emitter->speed_high);
            turn = RandomSigned(emitter->turn_low, emitter->turn_high);
            tilt = RandomRange(emitter->tilt_low, emitter->tilt_high);
            offset = RandomRange(emitter->offset_low, emitter->offset_high);
            point = emitter->random_point ? RandomIndex(particle->emitter->count) : 0;
            particle->next = (point + 1) % particle->emitter->count;
            Copy(&particle->history[0], &particle->emitter->points[point]);
            if (particle->emitter->anchors[point] != 0)
                Add(&particle->history[0], &particle->emitter->anchors[point]->position);
            Copy(&particle->target, &particle->emitter->points[particle->next]);
            if (particle->emitter->anchors[particle->next] != 0)
                Add(&particle->target, &particle->emitter->anchors[particle->next]->position);
            Subtract(&direction, &particle->target, &particle->history[0]);
            Normalize(&direction);
            if (IsSame(&direction, &D_00175328))
                Copy(&axis, &D_00175308);
            else
                Cross(&axis, &direction, &D_00175328);
            Copy(&particle->direction, &direction);
            func_0FD3B8(&particle->direction, &particle->direction, &axis, turn);
            func_0FD3B8(&particle->direction, &particle->direction, &direction, tilt);
            AddScaled(&particle->history[0], &particle->direction, offset);
            for (i = 1; i < 6; i++)
                Copy(&particle->history[i], &particle->history[i - 1]);
            Normalize(&particle->direction);
            Scale(&particle->direction, speed);
            particle->fade = Clamp(GetSettings(particle)->fade, 0.01f, 1.0f);
            particle->life_step = func_14A630(1.0f / particle->settings->life);
            particle->width = (int)(Clamp(GetSettings(particle)->width, 0.01f, 1.9f) * 32768.0f);
            fades = particle->history_fade;
            for (i = 0; i < 6; i++) {
                fade = &fades[i]; *fade = func_14A630(particle->fade * 32768.0f * i / 5.0f);
            }
        }
        count -= emitted;
    }
}
