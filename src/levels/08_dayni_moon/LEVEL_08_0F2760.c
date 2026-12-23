/* RAC5 role
 * Symbol: func_0F2760
 * Name: UpdateFlareParticle
 * Kind: descriptive
 * Subsystem: Particles / Updates
 * Confidence: medium
 * Behavior: Per-frame update of a flare particle. Counts down a start delay
 *   and then sets its color, counts down the lifetime and destroys the
 *   particle at zero, lowers the alpha near the end, rotates its two-component
 *   axis by a fixed angle, adds the growth to the size and, when a target is
 *   set, moves its anchor before that target.
 * Evidence: func_0F2930 computes the anchor point between the camera and a
 *   target, func_09F8E0 is PAR_UnitDestroy, and D_0023F258 holds the particle
 *   that is being updated. The setup code that stores this callback lies
 *   directly before it and is not accepted, so the name flare is inferred from
 *   the anchor.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0F2760; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0F2760 */
struct Tgt;

typedef struct Motion {
    float life;
    float fade_start;
    float sine;
    float cosine;
    float growth;
    float delay;
    unsigned int color;
    struct Tgt *target;
    float radius;
    unsigned char fade;
} Motion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;
    float anchor[3];
    float size;
    float axis_x;
    float axis_y;
    Motion motion;
} Particle;

struct Self;
struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_0023F258;
extern void func_09F8E0(int *address);
extern unsigned int func_233E00(float value);
extern void func_0F2930(struct Self *particle, struct Tgt *target);

static inline void DestroyParticle(Particle *particle)
{
    if (particle) {
        if (particle == D_0023F258.record)
            D_0023F258.record = 0;
        else
            func_09F8E0((int *)particle);
    }
}

static inline unsigned int SetAlpha(unsigned int color, float alpha)
{
    return (func_233E00(alpha) << 24) | (color & 0xFFFFFF);
}

static inline void Rotate(float *x, float *y, float sine, float cosine)
{
    float old_y = *y;
    float old_x = *x;

    *y = cosine * old_y - sine * old_x;
    *x = cosine * old_x + sine * old_y;
}

void func_0F2760(Particle *particle)
{
    Motion *motion = &particle->motion;

    if (motion->delay != 0.0f) {
        motion->delay -= 1.0f;
        if (!(motion->delay <= 0.0f))
            return;
        particle->color = motion->color;
        motion->delay = 0.0f;
    }
    if (motion->life != 0.0f) {
        motion->life -= 1.0f;
        if (motion->life <= 0.0f) {
            DestroyParticle(particle);
            return;
        }
    }
    if (motion->life < motion->fade_start) {
        float alpha = (float)(particle->color >> 24) - motion->fade;

        if (alpha < 0.0f)
            alpha = 0.0f;
        particle->color = SetAlpha(particle->color, alpha);
    }
    Rotate(&particle->axis_x, &particle->axis_y, motion->sine, motion->cosine);
    particle->size += motion->growth;
    if (motion->target)
        func_0F2930((struct Self *)particle, motion->target);
}
