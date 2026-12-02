/*
 * Combine invalid and expired particle removal through a common
 * compaction path.
 * The pinned link produces 656 of 676 bytes, first differing at +0x8 in
 * LEVEL_01. The surviving split-path attempt measures closer.
 */
typedef struct {
    unsigned char reserved_00[0x64];
    unsigned int flags;
} ParticleOwner;

typedef struct {
    unsigned char reserved_00[0x0C];
    ParticleOwner *owner;
    float x;
    float y;
    float remaining;
    float angle_step;
    const unsigned int *color_override;
    unsigned int color;
    float angle;
    float fade;
    float cosine;
    float sine;
} Particle;

typedef struct ParticleBatch ParticleBatch;
struct ParticleBatch {
    ParticleBatch *previous;
    ParticleBatch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
};

extern unsigned int func_1EB278(float value);

void func_0DE988(ParticleBatch *head)
{
    ParticleBatch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->records + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            float remaining = particle->remaining;
            ParticleOwner *owner;

            if (remaining > 0.0f) {
                remaining -= 1.0f;
                particle->remaining = remaining;
                if (remaining <= 0.0f)
                    goto remove;
            }

            owner = particle->owner;
            if (owner == 0 || (owner->flags & 0x00200007u) != 1) {
remove:
                if (particle == first) {
                    ++first;
                    particle = first;
                } else {
                    --end;
                    *particle = *end;
                }
            } else {
                float fade = particle->fade;
                float x;
                float y;

                if (fade != 0.0f) {
                    unsigned int color = particle->color;
                    float alpha = (float)(color >> 24) - fade;

                    if (alpha < 0.0f)
                        alpha = 0.0f;
                    particle->color = (color & 0x00FFFFFFu) | (func_1EB278(alpha) << 24);
                }
                if (particle->color_override != 0)
                    particle->color = *particle->color_override;

                x = particle->x;
                y = particle->y;
                particle->angle += particle->angle_step;
                particle->x = x * particle->cosine + y * particle->sine;
                particle->y = y * particle->cosine - x * particle->sine;
                ++particle;
            }
        } while (particle != end);

        batch->count = end - first;
        batch->first = first - batch->records;
    }
}
