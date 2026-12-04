/* USA LEVEL_01.REL at 0x10F198. Retained C candidate.
 * Pinned link: 276 of 292 bytes, 63 differing words, first at +0x0.
 * Reopen when this check is possible. Verify particle field lifetimes across both RNG calls and the sqrt fallback.
 */
struct N0973E8;

typedef struct {
    int flags;
    float magnitude;
    unsigned int color;
    float direction_x;
    float direction_y;
    float remaining;
    unsigned char state;
} Particle;

typedef struct {
    char pad_00[0x0C];
    float min_magnitude;
    float max_magnitude;
} EmissionRange;

extern char *func_097690(char *count, struct N0973E8 *group, int requested);
extern int rand(void);
extern float sqrtf(float value);

void func_10F198(struct N0973E8 *group, unsigned int color)
{
    int count = 0;
    Particle *particle = (Particle *)func_097690((char *)&count, group, 1);

    if (particle) {
        EmissionRange *range = *(EmissionRange **)((char *)group + 0x30);
        float minimum;
        float span;
        float y;

        particle->flags = 0;
        particle->remaining = 1.0f;
        particle->state = 0;
        minimum = range->min_magnitude;
        span = range->max_magnitude - minimum;
        {
            float fraction = (float)rand() * 4.656612873077392578125e-10f;
            particle->color = color;
            particle->magnitude = minimum + span * fraction;
        }
        y = ((float)rand() * 4.656612873077392578125e-10f) * 2.0f + -1.0f;
        particle->direction_y = y;
        particle->direction_x = sqrtf(1.0f - y * y);
    }
}
