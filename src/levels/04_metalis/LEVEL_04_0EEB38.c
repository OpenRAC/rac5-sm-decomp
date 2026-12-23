/* RAC5 role
 * Symbol: func_0EEB38
 * Name: UpdateFadingParticle
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Advances one particle by a frame. A new life is drawn first when
 *   the frame counter is zero; while the counter is above the end of the fade
 *   the four colour steps are added, the size moves towards its end size
 *   without passing it, the sprite is rotated by the stored sine and cosine
 *   step, and the counter goes down by one.
 * Evidence: func_0EEC70 fills exactly these fields: life, rotation step,
 *   colour steps, end size and size step. The colour bytes are added with
 *   shifts of 24, 16, 8 and 0.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0EEB38; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0EEB38 */
typedef struct {
    void *source;
    unsigned int life;
    float turn_sin;
    float turn_cos;
    unsigned int fade_until;
    signed char color_step[4];
    float end_size;
    float size_step;
} Motion;

typedef struct {
    char pad_00[8];
    unsigned int color;
    float position[3];
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

extern void func_0EEC70(Particle *particle);

static __inline__ void Turn(float *sine, float *cosine, float turn_sin, float turn_cos)
{
    float c = turn_cos * *cosine - turn_sin * *sine;
    float s = turn_cos * *sine + turn_sin * *cosine;

    *sine = s;
    *cosine = c;
}

void func_0EEB38(Particle *particle)
{
    Motion *motion = &particle->motion;

    if (motion->life == 0)
        func_0EEC70(particle);
    if (motion->life > motion->fade_until) {
        particle->color += motion->color_step[0] << 24;
        particle->color += motion->color_step[1] << 16;
        particle->color += motion->color_step[2] << 8;
        particle->color += motion->color_step[3];
    }
    if (particle->size < motion->end_size) {
        particle->size += motion->size_step;
        if (particle->size > motion->end_size)
            particle->size = motion->end_size;
    } else if (particle->size > motion->end_size) {
        particle->size += motion->size_step;
        if (particle->size < motion->end_size)
            particle->size = motion->end_size;
    }
    Turn(&particle->sine, &particle->cosine, motion->turn_sin, motion->turn_cos);
    motion->life--;
}
