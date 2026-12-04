/* USA LEVEL_01.REL:0x0E4950, 756 bytes. Initializes a particle with two vectors, a bounded lifetime, fade and start/end angles.
 * GNU EE divpad -O2 -G0 with GNU EE as and SN ld: 740 linked bytes,
 * 123 differing words by position, first differing byte +0x25.
 * Reopen when the next source hypothesis can be tested. Check how the texture halfword's lifetime, color clamp and FP angle constants affect the named import offsets.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct Particle {
    Vector position, velocity;
    unsigned short texture;
    signed char alpha_step;
    unsigned char life;
    short start_size, end_size;
    unsigned int color;
    float start_scale;
    float sin_start, cos_start;
    float sin_end, cos_end;
    float scale_step;
    float scale;
    float rotation_step;
    unsigned int flags;
} Particle;

extern unsigned char D_001F6464;
extern Particle *func_097658(int *ok, int handle, int count);
extern float ceilf(float value);
extern float cosf(float angle);
extern float sqrtf(float value);
extern int rand(void);

void func_0E4950(int handle, const Vector *position, const Vector *velocity,
                 unsigned int color, unsigned short texture, unsigned int flags,
                 float start_scale, float scale, float start_size, float end_size,
                 float end_angle, float scale_step, float rotation_step, float life)
{
    int ok;
    Particle *particle = func_097658(&ok, handle, 1);
    int min_life, life_frames, alpha_step;
    float angle, cosine, sine;

    if (!ok)
        return;
    min_life = D_001F6464 == 0;
    particle->start_scale = start_scale;
    particle->texture = texture;
    particle->color = color;
    particle->position = *position;
    particle->velocity = *velocity;
    particle->scale = scale;
    particle->start_size = (int)ceilf(start_size);
    particle->end_size = (int)ceilf(end_size);
    particle->scale_step = scale_step;
    particle->rotation_step = rotation_step;
    life_frames = (int)ceilf(life);
    if (life_frames > 255)
        life_frames = 255;
    if (life_frames < min_life)
        life_frames = min_life;
    particle->life = life_frames;

    alpha_step = (int)ceilf((float)(color >> 24) / end_size);
    particle->flags = flags;
    if (alpha_step > 127)
        alpha_step = 127;
    if (alpha_step < -128)
        alpha_step = -128;
    particle->alpha_step = alpha_step;

    angle = (float)rand() * 4.656612873077393e-10f * 6.283185307179586f - 3.141592653589793f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    particle->cos_start = cosine;
    particle->sin_start = sine;

    cosine = cosf(end_angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (end_angle < 0.0f)
        sine = -sine;
    particle->cos_end = cosine;
    particle->sin_end = sine;
}
