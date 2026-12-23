/* RAC5 role
 * Symbol: func_0E2318
 * Name: EmitDiscParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Emits the wanted number of particles from a disc around the up
 *   axis of the source matrix. Size, lifetime, speed, tilt, spin, start angle,
 *   gravity, colors and the place on the disc are drawn from the ranges of the
 *   settings with a multiplicative random sequence seeded by rand. Every
 *   particle gets a position and a velocity transformed by the matrix, the
 *   sine and cosine of its angle and spin, and the difference between its
 *   start and end values; the start fraction advances by the step argument
 *   from one particle to the next.
 * Evidence: The particle layout is that of the sister emitter at 0xE15B8,
 *   which has no radius. func_097658 and func_097690 return a list of new
 *   particles for a stream or a group, func_125D40 rotates the direction and
 *   func_125E78 transforms the point. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E2318; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0E2318 */
typedef struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
} Vec3;

typedef struct {
    float axis[3][4];
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    unsigned int start_color_min;
    unsigned int start_color_max;
    unsigned int end_color_min;
    unsigned int end_color_max;
    unsigned int life_min;
    unsigned int life_max;
    float speed_min;
    float speed_max;
    float start_size_min;
    float start_size_max;
    float end_size_min;
    float end_size_max;
    char pad30[4];
    float turn;
    float gravity_min;
    float gravity_max;
} Settings;

typedef struct {
    Matrix *matrix;
    float spread;
    float radius;
    Settings *settings;
} Source;

typedef struct {
    int stream;
    int is_group;
} Target;

typedef struct {
    float left;
    float rate;
    Vec3 position;
    Vec3 velocity;
    char pad20[4];
    float size;
    float size_range;
    float cosine;
    float sine;
    float turn_cosine;
    float turn_sine;
    float gravity;
    float alpha_range;
    float blue_range;
    float green_range;
    float red_range;
    unsigned char alpha;
    unsigned char blue;
    unsigned char green;
    unsigned char red;
} Particle;

extern "C" {
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern void func_125D40(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_125E78(Vec3 *out, Matrix *matrix, Vec3 *in);
extern Particle *func_097658(int *count, int stream, int wanted);
extern Particle *func_097690(int *count, int stream, int wanted);
extern void func_0E2318(Target *target, Source *source, int wanted, float start, float step);
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

#define SIN_COS(angle, sine, cosine)                  \
    {                                                 \
        float c = cosf(angle);                        \
        float s = Sqrt(1.0f - c * c);                 \
                                                      \
        if (angle < 0.0f) {                           \
            s = -s;                                   \
        }                                             \
        sine = s;                                     \
        cosine = c;                                   \
    }

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void func_0E2318(Target *target, Source *source, int wanted, float start, float step)
{
    Settings *settings = source->settings;
    float size_min = settings->start_size_min;
    float size_range = (settings->start_size_max - size_min) * 4.656613e-10f;
    float end_size_min = settings->end_size_min;
    float end_size_range = (settings->end_size_max - end_size_min) * 4.656613e-10f;
    float life_min = settings->life_min;
    float life_range = (settings->life_max - settings->life_min) * 4.656613e-10f;
    float speed_min = settings->speed_min;
    float speed_range = (settings->speed_max - speed_min) * 4.656613e-10f;
    float spread_range = source->spread * 4.656613e-10f;
    float turn_min = -settings->turn;
    float turn_range = (settings->turn + settings->turn) * 4.656613e-10f;
    float gravity_min = settings->gravity_min;
    float gravity_range = (settings->gravity_max - gravity_min) * 4.656613e-10f;
    float radius_range = source->radius * 4.656613e-10f;
    Matrix *matrix = source->matrix;
    float red = settings->start_color_min & 0xFF;
    float green = (settings->start_color_min >> 8) & 0xFF;
    float blue = (settings->start_color_min >> 16) & 0xFF;
    float alpha = (settings->start_color_min >> 24) & 0xFF;
    float top_red = settings->start_color_max & 0xFF;
    float top_green = (settings->start_color_max >> 8) & 0xFF;
    float top_blue = (settings->start_color_max >> 16) & 0xFF;
    float top_alpha = (settings->start_color_max >> 24) & 0xFF;
    float red_range = (top_red - red) * 4.656613e-10f;
    float green_range = (top_green - green) * 4.656613e-10f;
    float blue_range = (top_blue - blue) * 4.656613e-10f;
    float alpha_range = (top_alpha - alpha) * 4.656613e-10f;
    float end_red = settings->end_color_min & 0xFF;
    float end_green = (settings->end_color_min >> 8) & 0xFF;
    float end_blue = (settings->end_color_min >> 16) & 0xFF;
    float end_alpha = (settings->end_color_min >> 24) & 0xFF;
    float end_top_red = settings->end_color_max & 0xFF;
    float end_top_green = (settings->end_color_max >> 8) & 0xFF;
    float end_top_blue = (settings->end_color_max >> 16) & 0xFF;
    float end_top_alpha = (settings->end_color_max >> 24) & 0xFF;
    float end_red_range = (end_top_red - end_red) * 4.656613e-10f;
    float end_green_range = (end_top_green - end_green) * 4.656613e-10f;
    float end_blue_range = (end_top_blue - end_blue) * 4.656613e-10f;
    float end_alpha_range = (end_top_alpha - end_alpha) * 4.656613e-10f;
    float phase = start;
    float seed = rand();

    while (wanted > 0) {
        int count;
        Particle *list;
        Particle *particle;
        Particle *end;

        if (target->is_group == 0) {
            list = func_097658(&count, target->stream, wanted);
        } else {
            list = func_097690(&count, target->stream, wanted);
        }

        if (count == 0) {
            break;
        }
        end = list + count;
        for (particle = list; particle != end; particle++) {
            float color_seed = NextSeed(seed);
            float size_seed = NextSeed(color_seed);
            float size = size_min + size_range * size_seed;
            float end_size_seed = NextSeed(size_seed);
            float end_size = end_size_min + end_size_range * end_size_seed;
            float life_seed = NextSeed(end_size_seed);
            float life = life_min + life_range * life_seed;
            float speed_seed = NextSeed(life_seed);
            float speed = speed_min + speed_range * speed_seed;
            float tilt_seed = NextSeed(speed_seed);
            float tilt = spread_range * tilt_seed + 0.0f;
            float turn_seed = NextSeed(tilt_seed);
            float around = turn_seed * 2.9258362e-09f + -3.1415927f;
            float spin_seed = NextSeed(turn_seed);
            float spin = turn_min + turn_range * spin_seed;
            float angle_seed = NextSeed(spin_seed);
            float angle = angle_seed * 2.9258362e-09f + -3.1415927f;
            float gravity_seed = NextSeed(angle_seed);
            float gravity = gravity_min + gravity_range * gravity_seed;
            float end_color_seed = NextSeed(gravity_seed);
            float radius_seed = NextSeed(end_color_seed);
            float radius = radius_range * radius_seed + 0.0f;
            float place_seed = NextSeed(radius_seed);
            float place_angle = place_seed * 2.9258362e-09f + -3.1415927f;
            float rate;
            float tilt_cosine;
            float tilt_sine;
            float cosine;
            float sine;
            float angle_cosine;
            float angle_sine;
            float spin_cosine;
            float spin_sine;
            float start_red;
            float start_green;
            float start_blue;
            float start_alpha;
            float final_red;
            float final_green;
            float final_blue;
            float final_alpha;

            seed = place_seed;
            SIN_COS(tilt, tilt_sine, tilt_cosine);
            SIN_COS(around, sine, cosine);

            Vec3 local;
            Vec3 up;
            Vec3 direction = { { { cosine * tilt_sine, tilt_cosine, sine * tilt_sine } } };

            up = direction;
            local = up;
            func_125D40(&direction, matrix, &local);
            SIN_COS(place_angle, sine, cosine);

            Vec3 point;
            Vec3 middle;
            Vec3 offset = { { { cosine * radius, 0.0f, sine * radius } } };

            middle = offset;
            point = middle;

            start_red = red + color_seed * red_range;
            start_green = green + color_seed * green_range;
            start_blue = blue + color_seed * blue_range;
            start_alpha = alpha + color_seed * alpha_range;
            final_red = end_red + end_color_seed * end_red_range;
            final_green = end_green + end_color_seed * end_green_range;
            final_blue = end_blue + end_color_seed * end_blue_range;
            final_alpha = end_alpha + end_color_seed * end_alpha_range;
            particle->alpha = (int)final_alpha;
            particle->blue = (int)final_blue;
            particle->green = (int)final_green;
            particle->red = (int)final_red;
            particle->alpha_range = start_alpha - final_alpha;
            particle->blue_range = start_blue - final_blue;
            particle->green_range = start_green - final_green;
            particle->red_range = start_red - final_red;

            rate = 1.0f / life;
            SIN_COS(angle, angle_sine, angle_cosine);
            particle->cosine = angle_cosine;
            particle->sine = angle_sine;
            SIN_COS(spin, spin_sine, spin_cosine);
            particle->turn_sine = spin_sine;
            particle->turn_cosine = spin_cosine;
            func_125E78(&particle->position, matrix, &point);
            Scale(&particle->velocity, &direction, speed);
            particle->left = 1.0f - phase * rate;
            particle->rate = rate;
            particle->size_range = size - end_size;
            particle->gravity = gravity;
            particle->size = end_size;
            phase += step;
        }
        wanted -= count;
    }
}
