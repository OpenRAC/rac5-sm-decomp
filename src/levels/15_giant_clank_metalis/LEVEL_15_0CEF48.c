/* RAC5 role
 * Symbol: func_0CEF48
 * Name: EmitDebrisParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of debris particles in batches as
 *   large as the stream grants. Each one starts at a random distance in a
 *   random direction around the center of the emission and moves outward;
 *   size, life and speed come from the ranges of the emission, scaled by its
 *   size and strength. The color is darkened by a random shade. A random value
 *   picks one of eight orientations of one frame of the texture, packed in one
 *   word from the texture width and the frame height. The last two arguments,
 *   a time and a step, are not read.
 * Evidence: func_07B5A8 hands out runs of 48-byte records and their count,
 *   func_07B840 and func_07D2E8 give the texture word of the stream and its
 *   width and height, and the generator uses the constants 16807, 127773 and
 *   2836. The accepted emitter that calls it uses it for the debris of an
 *   effect next to sparks and smoke. The alpha byte of the color is not
 *   copied.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CEF48, LEVEL_21.REL + 0x0CEF48; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CEF48 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float size_min;
    float pad_04;
    float life_min;
    float pad_0C;
    float speed_min;
    float pad_14;
    unsigned int color;
    float shade_min;
    float pad_20;
    float size_scale;
    float life_scale;
    float speed_scale;
    float shade_scale;
} Ranges;

typedef struct {
    char pad_00[0x14];
    int frame;
    int frame_shift;
} Sheet;

typedef struct {
    Vec3 origin;
    float radius_min;
    float radius_max;
    float size;
    float strength;
    Ranges *ranges;
    Sheet *sheet;
} Emission;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    unsigned int corners;
    Sheet *sheet;
} Particle;

typedef struct {
    unsigned int first;
    unsigned int second;
    int tail[0];
} Pair;

typedef struct {
    Pair at[8];
} PairTable;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *granted, int stream, int count);
extern int func_07B840(int stream);
extern void func_07D2E8(int *width, int *height, int texture);

static inline float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_0CEF48(int stream, Emission *emission, int count, float time, float step)
{
    Ranges *ranges = emission->ranges;
    Sheet *sheet = emission->sheet;
    float radius_min = emission->radius_min;
    float radius_scale = (emission->radius_max - radius_min) * 4.656612873077393e-10f;
    float size_min = ranges->size_min * emission->size;
    float size_scale = ranges->size_scale * emission->size;
    float life_min = ranges->life_min;
    float life_scale = ranges->life_scale * emission->strength;
    float speed_min = ranges->speed_min * emission->strength;
    float speed_scale = ranges->speed_scale;
    float shade_min = ranges->shade_min;
    float shade_scale = ranges->shade_scale;
    float red = ranges->color & 0xFF;
    float green = (ranges->color >> 8) & 0xFF;
    float blue = (ranges->color >> 16) & 0xFF;
    float x = emission->origin.x;
    float y = emission->origin.y;
    float z = emission->origin.z;
    int width;
    int height;

    func_07D2E8(&width, &height, ((unsigned int)func_07B840(stream) >> 16) & 0x7FF);
    {
        unsigned int right = width;
        unsigned int row = (height >> sheet->frame_shift) << 16;
        unsigned int top = row * sheet->frame;
        unsigned int bottom = top + row;
        unsigned int middle = right >> 1;
        PairTable corners;
        PairTable table = {{
            {top, middle | bottom},
            {bottom, middle | top},
            {middle | top, bottom},
            {middle | bottom, top},
            {middle | top, right | bottom},
            {middle | bottom, right | top},
            {right | top, middle | bottom},
            {right | bottom, middle | top}
        }};
        float seed;
        int granted;

        corners = table;
        seed = (float)rand();
        while (count > 0) {
            Particle *list = func_07B5A8(&granted, stream, count);
            Particle *particle;
            Particle *end;

            if (granted == 0)
                break;
            end = list + granted;
            for (particle = list; particle != end; particle++) {
                float radius, size, life, speed, shade, angle, cosine, sine, flat;
                float dx, dy, dz;
                float r1, r2, r3, r4, r5, r6, r7;
                int corner;
                Pair *pair;

                radius = radius_min + radius_scale * seed;
                r1 = NextRandom(seed);
                size = size_min + size_scale * r1;
                r2 = NextRandom(r1);
                life = life_min + life_scale * r2;
                r3 = NextRandom(r2);
                speed = speed_min + speed_scale * r3;
                r4 = NextRandom(r3);
                dz = r4 * 9.313225746154785e-10f + -1.0f;
                r5 = NextRandom(r4);
                angle = r5 * 2.925836239953128e-09f + -3.1415927410125732f;
                r6 = NextRandom(r5);
                shade = shade_min + shade_scale * r6;
                r7 = NextRandom(r6);
                corner = (int)(r7 * 3.725290298461914e-09f) & 7;
                seed = r7;
                cosine = cosf(angle);
                sine = SineFromCosine(angle, cosine);
                flat = Sqrt(1.0f - dz * dz);
                dx = cosine * flat;
                dy = sine * flat;
                particle->age = 0.0f;
                particle->rate = 1.0f / life;
                Set(&particle->position, x + dx * radius, y + dy * radius, z + dz * radius);
                Set(&particle->velocity, dx * speed, dy * speed, dz * speed);
                particle->size = size;
                particle->sheet = sheet;
                particle->color = ((int)(blue * shade) << 16) | ((int)(green * shade) << 8) | (int)(red * shade);
                pair = &corners.at[corner];
                particle->corners = pair->first | (pair->second << 2);
            }
            count -= granted;
        }
    }
}
