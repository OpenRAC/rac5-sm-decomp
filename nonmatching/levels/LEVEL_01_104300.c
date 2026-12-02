/* USA LEVEL_01.REL 0x104300, retained for matching review.
 * The pinned profile links 388 of 412 bytes and first differs at +0x0.
 * Recover the signed random remainder and the interpolation-state lifetime.
 */
typedef struct Particle Particle;

typedef struct {
    float x, y, z;
    float start, end;
    char reserved_14[0x0C];
    float fraction;
    char reserved_24[4];
    unsigned int packed_color;
    float rate;
    char reserved_30[0x0C];
    float minimum_y;
} ParticleMotion;

struct Particle {
    void (*update)(Particle *);
    char reserved_04[0x0C];
    float y;
    char reserved_14[4];
    float spin;
    char reserved_1C[8];
    ParticleMotion motion;
};

extern int rand(void);
extern void func_104238(Particle *particle);
extern void func_0E4F40(Particle *particle);

int func_104300(Particle *particle)
{
    float spin = (float)rand() * 4.656612873077393e-10f * 0.058f - 0.029f;
    int sign = rand() % 2;
    ParticleMotion *motion = &particle->motion;
    float y = particle->y;
    float minimum_y;

    particle->spin = spin * ((float)sign * 2.0f - 1.0f) + 0.03f;
    minimum_y = motion->minimum_y;
    if (y < minimum_y) {
        float alpha;

        particle->y = minimum_y + 0.03f;
        motion->start = 15.0002985f;
        motion->end = 7.50014925f;
        alpha = (float)(motion->packed_color >> 24);
        motion->fraction = 0.0f;
        motion->y = -0.002f;
        motion->x = motion->fraction;
        motion->z = motion->fraction;
        motion->rate = alpha / (motion->start - motion->end);
        particle->update = func_104238;
        return 1;
    }

    func_0E4F40(particle);
    return 0;
}
