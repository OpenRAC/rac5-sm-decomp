/* RAC5 role
 * Symbol: func_1B7AC8
 * Name: EmitSpriteParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a requested number of sprite particles from a point, in as
 *   many blocks as the particle engine grants. One random number starts a
 *   cheap float generator that gives each particle a life, a speed, a flight
 *   angle and a turn angle with random sign. The particle stores its velocity,
 *   the cosine and sine of the turn, its rate and an age that accounts for the
 *   part of the frame already passed, and starts at the point plus the
 *   matching share of the drift.
 * Evidence: The constants 16807, 127773 and 2836 are those of a well-known
 *   multiplicative generator, as in other accepted emitters. func_090580 is
 *   the engine's emit function. The ranges come from the record that
 *   LEVEL_01:0x1E6CC0 derives. The meaning of the last configuration fields is
 *   not needed here and not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1B7AC8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1B7AC8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float fade_start;
    float size_end;
    float size_start;
    unsigned int color;
    Vec3 drift;
    float turn_min;
    float turn_max;
    float life_range;
    float speed_range;
    float size_range;
    float fade_rate;
    unsigned int rgb;
    float alpha;
    float turn_range;
} SpriteConfig;

typedef struct {
    float age;
    Vec3 position;
    SpriteConfig *config;
    float rate;
    float velocity_x;
    float velocity_y;
    float turn_cosine;
    float turn_sine;
} Sprite;

extern int rand(void);
extern float cosf(float angle);
extern float fabsf(float value);
extern float floorf(float value);
extern float sqrtf(float value);
extern Sprite *func_090580(int *granted, int emitter, int wanted);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_1B7AC8(int emitter, SpriteConfig *config, const Vec3 *position, int wanted, float start, float step)
{
    float life_min = config->life_min;
    float life_range = config->life_range;
    float speed_min = config->speed_min;
    float speed_range = config->speed_range;
    float turn_min = config->turn_min;
    float turn_range = config->turn_range;
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float phase = start;
    float seed = rand();
    int granted;
    Sprite *first;

    while (wanted > 0 && (first = func_090580(&granted, emitter, wanted), granted != 0)) {
        Sprite *sprite = first;
        Sprite *end = first + granted;

        for (; sprite != end; sprite++) {
            float life;
            float rate;
            float left;
            float px, py, pz;
            float speed;
            float angle;
            float turn;
            float cosine;
            float sine;
            float turn_cosine;
            float turn_sine;

            seed = NextSeed(seed);
            life = life_min + life_range * seed;
            rate = 1.0f / life;
            sprite->rate = rate;
            left = 1.0f - phase;
            px = x + config->drift.x * left;
            py = y + config->drift.y * left;
            pz = z + config->drift.z * left;
            seed = NextSeed(seed);
            speed = speed_min + speed_range * seed;
            seed = NextSeed(seed);
            angle = seed * 2.9258362e-09f + -3.1415927f;
            seed = NextSeed(seed);
            turn = turn_min + turn_range * seed;
            seed = NextSeed(seed);
            turn *= 1.0f - floorf(seed * 4.656613e-10f + 0.5f) * 2.0f;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            turn_cosine = cosf(turn);
            turn_sine = Sqrt(1.0f - turn_cosine * turn_cosine);
            if (turn < 0.0f)
                turn_sine = -turn_sine;
            sprite->velocity_x = cosine * speed;
            sprite->velocity_y = sine * speed;
            sprite->turn_cosine = turn_cosine;
            sprite->turn_sine = turn_sine;
            Set(&sprite->position, px, py, pz);
            sprite->config = config;
            sprite->age = 1.0f - left * rate;
            phase += step;
        }
        wanted -= granted;
    }
}
