/* USA LEVEL_04.REL:0x0757D8. Updates the emitter midpoint and its active particles.
 * Pinned GNU EE with -mno-check-zero-division emits 552 bytes and first differs at +0x08.
 * Reopen with the emitter loop live ranges and a control for the single square-root delay word.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Part {
    char unknown[0x48];
    struct Part *next;
} Part;

typedef struct Anim {
    Vec3 start_to_midpoint;
    Vec3 *start;
    Vec3 to_end;
    Vec3 *end;
    Vec3 *direction;
    char unknown_24[0xC];
    Vec3 midpoint;
    Part *first;
    char unknown_40[0xA];
    unsigned char active_count;
} Anim;

typedef struct Def {
    char unknown_00[0x20];
    float offset_scale;
    char unknown_24[0x34];
    int reinitialization_period;
} Def;

extern float sqrtf(float x);
extern int rand(void);
extern void func_0755A8(Anim *animation, Def *definition, Part *particle);
extern void func_074A78(Anim *animation, Def *definition, Part *particle);

static __inline__ void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void func_0757D8(Anim *animation, Def *definition)
{
    Vec3 delta;
    Vec3 *midpoint;
    const Vec3 *base;
    const Vec3 *direction;
    float scale;
    int period;
    int reinitialize;
    unsigned int i = 0;
    Part *particle;

    subtract(&delta, animation->end, animation->start);
    (void)sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    midpoint = &animation->midpoint;
    midpoint->x = delta.x * 0.5f;
    midpoint->y = delta.y * 0.5f;
    midpoint->z = delta.z * 0.5f;

    base = animation->start;
    midpoint->x += base->x;
    midpoint->y += base->y;
    midpoint->z += base->z;

    direction = animation->direction;
    scale = definition->offset_scale;
    midpoint->x += direction->x * scale;
    midpoint->y += direction->y * scale;
    midpoint->z += direction->z * scale;

    subtract(&animation->start_to_midpoint, midpoint, animation->start);
    subtract(&animation->to_end, animation->end, midpoint);

    period = definition->reinitialization_period;
    reinitialize = rand() % period < 1;
    particle = animation->first;
    while (i < animation->active_count && particle != 0) {
        if (reinitialize) {
            func_0755A8(animation, definition, particle);
        }
        func_074A78(animation, definition, particle);
        i++;
        particle = particle->next;
    }
}
