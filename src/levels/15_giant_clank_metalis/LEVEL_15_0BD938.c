/* RAC5 role
 * Symbol: func_0BD938
 * Name: UpdateTurningSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Steps the sprites of every emitter in a ring. A sprite is
 *   dropped when its life counter runs out or when its owner is missing or
 *   does not have the wanted flag state: the first one by moving the start of
 *   the live range, any other by copying the last sprite over it. For a live
 *   sprite the alpha part of the color is lowered by the fade value down to
 *   zero, a shared color replaces its own when one is set, the angle grows by
 *   the turn step and the offset is rotated with the stored sine and cosine.
 *   The start index and the count are stored again.
 * Evidence: The registration at LEVEL_01:0x0DD080 passes this address as a
 *   callback for records of 0x38 bytes, the sprite size used here. func_13FF70
 *   is the module copy of the float to unsigned conversion. The owner test
 *   reads the flag word at +0x64 with the mask 0x200007; the names of these
 *   bits are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0BD938, LEVEL_21.REL + 0x0BD938; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0BD938 */
typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Owner;

typedef struct {
    char pad_00[0xC];
    Owner *owner;
    float x;
    float y;
    float life;
    float turn;
    const unsigned int *shared_color;
    unsigned int color;
    float angle;
    float fade;
    float cosine;
    float sine;
} Particle;

typedef struct Emitter {
    struct Emitter *prev;
    struct Emitter *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Emitter;

extern unsigned int func_13FF70(float value);

#define DROP(p, first, end)         \
    {                               \
        if (p == first) {           \
            first++;                \
            p = first;              \
        } else {                    \
            end--;                  \
            *p = *end;              \
        }                           \
    }

static __inline__ float Alpha(unsigned int color)
{
    return (float)(color >> 24);
}

static __inline__ unsigned int SetAlpha(unsigned int color, float alpha)
{
    return (func_13FF70(alpha) << 24) | (color & 0xFFFFFF);
}

static __inline__ void Turn(Particle *p)
{
    float x;
    float y;
    float s;
    float c;

    p->angle += p->turn;
    y = p->y;
    x = p->x;
    s = p->sine;
    c = p->cosine;
    p->y = c * y - s * x;
    p->x = c * x + s * y;
}

void func_0BD938(Emitter *head)
{
    Emitter *e;

    for (e = head->next; e != head; e = e->next) {
        Particle *first = e->particles + e->first;
        Particle *end = first + e->count;
        Particle *p = first;

        do {
            if (p->life > 0.0f) {
                p->life -= 1.0f;
                if (p->life <= 0.0f) {
                    DROP(p, first, end)
                    continue;
                }
            }
            if (p->owner == 0 || (p->owner->flags & 0x200007) != 1) {
                DROP(p, first, end)
                continue;
            }
            if (p->fade != 0.0f) {
                float alpha = Alpha(p->color) - p->fade;

                if (alpha < 0.0f)
                    alpha = 0.0f;
                p->color = SetAlpha(p->color, alpha);
            }
            if (p->shared_color != 0)
                p->color = *p->shared_color;
            Turn(p);
            p++;
        } while (p != end);
        e->count = end - first;
        e->first = first - e->particles;
    }
}
