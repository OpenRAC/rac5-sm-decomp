/* RAC5 role
 * Symbol: func_0BBC88
 * Name: UpdateFadedSprites
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Update callback of the faded sprites. It lowers the life of each
 *   particle by a thirtieth, takes the shrink value from its size without
 *   going below zero and adds the step to its alpha time. A particle whose
 *   life is over is removed, by moving the start of the list or by copying the
 *   last particle over it, and the first index and count of the list are
 *   stored.
 * Evidence: No direct call exists: LEVEL_01:0x0DBF48 passes this address
 *   together with the vertex callback LEVEL_01:0x0DB810, which reads the size
 *   and the alpha time of the same 0x6C-byte records.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0BBC88, LEVEL_21.REL + 0x0BBC88; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0BBC88 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Fade {
    float life;
    float pad04;
    float shrink;
    int alpha_start;
    int alpha_end;
    float alpha_time;
    float alpha_step;
} Fade;

typedef struct Particle {
    char pad00[4];
    unsigned char hidden;
    char pad05;
    short depth_bias;
    unsigned int color;
    Vec3 position;
    float size;
    char pad1C[8];
    Fade fade;
    const Vec3 *source;
    unsigned char on_camera;
    unsigned char view_mask;
    char pad46[0x26];
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void Limit(float *value, float low)
{
    *value = *Max(value, &low);
}

static __inline__ void Shrink(float *value, float amount)
{
    *value -= amount;
    Limit(value, 0.0f);
}

void func_0BBC88(ParticleList *head)
{
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *first = list->particles + list->first;
        Particle *end = first + list->count;
        Particle *particle = first;

        do {
            Fade *fade = &particle->fade;

            particle->fade.life -= 0.03333333507180214f;
            if (particle->fade.life <= 0.0f) {
                if (particle == first) {
                    first++;
                    particle = first;
                } else {
                    end--;
                    *particle = *end;
                }
            } else {
                Shrink(&particle->size, fade->shrink);
                fade->alpha_time += fade->alpha_step;
                particle++;
            }
        } while (particle != end);
        list->count = end - first;
        list->first = first - list->particles;
    }
}
