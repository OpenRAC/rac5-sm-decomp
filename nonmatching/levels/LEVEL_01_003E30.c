/* LEVEL_01.REL:0x003E30 advances a state vector interpolation and updates its displacement. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char padding_00[0x60];
    Vec3 reference;
    char padding_6c[0x100];
    Vec3 position;
    Vec3 start;
    Vec3 target;
    float phase;
    float step;
    Vec3 previous;
    Vec3 base_displacement;
    Vec3 displacement;
    Vec3 displacement_delta;
    Vec3 planar_delta;
    float planar_length;
} State;

extern char *D_001EF254;
extern void func_007B80(float);
extern float sqrtf(float);

#define STATE ((State *)D_001EF254)

static inline void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_003E30(void)
{
    Vec3 previous;
    float phase, inverse, projection;

    STATE->previous = STATE->position;
    previous = STATE->position;
    STATE->phase += STATE->step;
    phase = STATE->phase;
    if (1.0f <= phase) {
        STATE->phase = 1.0f;
        STATE->position = STATE->target;
    } else {
        inverse = 1.0f - phase;
        STATE->position.x = STATE->start.x * inverse + STATE->target.x * phase;
        STATE->position.y = STATE->start.y * inverse + STATE->target.y * phase;
        STATE->position.z = STATE->start.z * inverse + STATE->target.z * phase;
    }
    subtract(&STATE->displacement, &STATE->position, &previous);
    subtract(&STATE->displacement_delta, &STATE->displacement, &STATE->base_displacement);
    projection = dot(&STATE->displacement_delta, &STATE->reference);
    STATE->planar_delta.x = STATE->displacement_delta.x - STATE->reference.x * projection;
    STATE->planar_delta.y = STATE->displacement_delta.y - STATE->reference.y * projection;
    STATE->planar_delta.z = STATE->displacement_delta.z - STATE->reference.z * projection;
    STATE->planar_length = sqrtf(dot(&STATE->planar_delta, &STATE->planar_delta));
    if (STATE->base_displacement.y != 0.0f)
        func_007B80(STATE->base_displacement.y);
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 564/616 bytes, 151 differing words, first difference +0x0.
 * Remaining work
 * Recover the object state layout and the ordering of shared-state reloads across state
 * branches.
 */
