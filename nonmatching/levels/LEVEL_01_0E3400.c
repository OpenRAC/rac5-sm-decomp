/* USA LEVEL_01.REL:0x0E3400, 592 bytes. Allocates and initializes a particle with two independently fading colors.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 552 linked bytes,
 * 146 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Reconcile the two allocator declarations across placements and verify the quad-save and divide spacing on accepted level controls before another code-generation trial.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

struct Part;

typedef struct ParticleInit {
    void (*update)(struct Part *);
    unsigned int reserved_04;
    unsigned int color_a;
    Vector position_a;
    float scale_a;
    unsigned int color_b;
    Vector position_b;
    float scale_b;
    Vector velocity;
    short life;
    unsigned short reserved_3e;
    float fade_a, fade_b;
    float alpha_a, alpha_b;
    unsigned char reserved_50[12];
    unsigned int rgb_a;
    unsigned char reserved_60[12];
    unsigned int rgb_b;
} ParticleInit;

extern unsigned int D_00297DC0[];
extern unsigned int D_002068BC;
extern void *func_093AB0(int level, int mode, unsigned int type, int kind, int flag);
extern void *func_093BC8(int level, int mode, unsigned int type, int kind, int flag);
extern void func_0E3650(struct Part *record);

struct Part *func_0E3400(unsigned char level, const Vector *position_a, const Vector *position_b,
                         const Vector *velocity, unsigned int color_a, unsigned int color_b,
                         unsigned char fade_a, unsigned char fade_b, int mode, int type_index,
                         unsigned char flag, unsigned char alternate, float scale, float life)
{
    struct Part *record;
    ParticleInit *particle;
    unsigned short type = D_00297DC0[type_index];

    if (alternate)
        record = func_093AB0(level, mode, type, 0, flag != 0);
    else
        record = func_093BC8(level, mode, type, 0, flag != 0);

    if (!record)
        return 0;
    particle = (ParticleInit *)record;
    particle->color_a = color_a;
    particle->color_b = color_b;
    particle->update = func_0E3650;
    particle->position_a = *position_a;
    particle->position_b = *position_b;
    particle->scale_b = scale;
    particle->scale_a = scale;
    D_002068BC++;
    particle->velocity = *velocity;
    particle->life = (int)life;
    if (fade_a) {
        particle->alpha_a = (float)(color_a >> 24);
        particle->rgb_a = color_a & 0xffffff;
        particle->fade_a = particle->alpha_a / (life * 0.5f);
    } else {
        particle->fade_a = 0.0f;
    }
    if (fade_b) {
        particle->alpha_b = (float)(color_b >> 24);
        particle->rgb_b = color_b & 0xffffff;
        particle->fade_b = particle->alpha_b / life;
    } else {
        particle->fade_b = 0.0f;
    }
    return record;
}
