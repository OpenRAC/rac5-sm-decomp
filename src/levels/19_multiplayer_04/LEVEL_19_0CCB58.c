/* RAC5 role
 * Symbol: func_0CCB58
 * Name: StartGroupFadeOut
 * Kind: descriptive
 * Subsystem: Particles / Group
 * Confidence: medium
 * Behavior: Starts the last phase of a particle group. It stores a scale,
 *   combines the given color with the alpha of the settings, sets the group
 *   state to 2, remembers the current time and takes the fade time from the
 *   settings. Every particle in the ring of chunks then gets the sine and
 *   cosine of a random angle between 0.01 and 0.1 to either side, its two
 *   progress values are cleared and it takes the speed of the group.
 * Evidence: func_197EE0 is the float to unsigned conversion of the module.
 *   The chunks form a ring that starts at the group itself, with 64-byte
 *   records. That the phase is a fade-out is inferred from the callers, which
 *   use it when an object changes state, and from the stored start time.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0CCB58; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0CCB58 */
typedef struct {
    char pad00[0x14];
    float fade_time;
    float alpha;
} Settings;

typedef struct {
    char pad00[8];
    float sine;
    float cosine;
    char pad10[0x18];
    float offset;
    float speed;
    float age;
    char pad34[0xC];
} Particle;

typedef struct Chunk {
    int pad00;
    struct Chunk *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Chunk;

typedef struct {
    Chunk ring;
    char pad10[4];
    int state;
    int time;
    unsigned int color;
    float fade;
    float scale;
    float speed;
    int start;
    Settings *settings;
} Group;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int func_197EE0(float value);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

/* A value between low and high, with a random sign. */
static __inline__ float RandomEitherSide(float low, float high)
{
    float range = high - low;
    float offset = range * RandomFloat();

    return (low + offset) * ((float)RandomInt(2) * 2.0f + -1.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

void func_0CCB58(float scale, Group *group, unsigned int color)
{
    Chunk *chunk;
    Particle *particle;
    Particle *end;
    float angle;
    float cosine;
    float sine;

    group->scale = scale;
    chunk = group->ring.next;
    group->color = (func_197EE0(group->settings->alpha) << 24) | color;
    group->state = 2;
    group->start = group->time;
    group->fade = group->settings->fade_time;
    for (; chunk != &group->ring; chunk = chunk->next) {
        particle = chunk->particles + chunk->first;
        end = particle + chunk->count;
        do {
            angle = RandomEitherSide(0.01f, 0.1f);
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f) {
                sine = -sine;
            }
            particle->sine = sine;
            particle->cosine = cosine;
            particle->age = 0.0f;
            particle->offset = 0.0f;
            particle->speed = group->speed;
            particle++;
        } while (particle != end);
    }
}
