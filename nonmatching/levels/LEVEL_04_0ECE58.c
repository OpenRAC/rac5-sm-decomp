/* USA LEVEL_04 0x0ECE58, gnu-ee-trial-divpad with gnu-ee-trial.
 * Linked body 508/504 bytes, 70 differing words.
 * First differing word at +0x84.
 * Recover the frame and branch scheduling around the first store. Writing it on both paths preserved retail topology and increased the byte difference.
 */

/* Creates a particle with a fixed origin or an attached origin. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Particle {
    void *update;
    unsigned int flags;
    unsigned int color;
    Vec3 position;
    float value;
} Particle;

typedef struct {
    Particle base;
    char unknown[8];
    float first;
    float second;
    float sine;
    float cosine;
    float extra;
    float fade;
    unsigned int original_color;
    void *attachment;
    float last;
    unsigned char alpha_step;
} AttachedParticle;

typedef struct {
    unsigned short kind;
    unsigned short unknown;
} ParticleKind;

extern char D_000ED050[];
extern ParticleKind D_002B25C0[];
extern Particle *func_096A80(int, int, int, int, int);
extern void func_0ED220(AttachedParticle *, void *);
extern float cosf(float);
extern float sqrtf(float);

AttachedParticle *func_0ECE58(int group, const Vec3 *position, unsigned int color,
                             void *attachment, int layer, int kind, float value,
                             float first, float second, float angle,
                             float extra, float fade, float last)
{
    AttachedParticle *particle =
        (AttachedParticle *)func_096A80(group, layer, D_002B25C0[kind].kind, 1, 1);
    float cosine;
    float sine;

    if (!particle)
        return 0;

    particle->base.value = value;
    particle->base.color = color;
    particle->base.update = D_000ED050;
    if (attachment) {
        func_0ED220(particle, attachment);
    } else {
        particle->base.position.x = position->x;
        particle->base.position.y = position->y;
        particle->base.position.z = position->z;
    }
    particle->first = first;
    particle->second = second;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    particle->sine = sine;
    particle->cosine = cosine;
    particle->extra = extra;
    particle->attachment = attachment;
    particle->last = last;
    particle->fade = fade;
    particle->original_color = color;
    if (fade != 0.0f)
        particle->base.color = 0;
    particle->alpha_step = (int)((float)(color >> 24) / (first - second + 0.95f));
    return particle;
}
