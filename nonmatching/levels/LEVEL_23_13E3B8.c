/* USA LEVEL_23.REL:0x13E3B8.
 * 1452 body bytes, followed by four zero alignment bytes. The divpad route
 * emits 1432 bytes with 318 differing words, first at +0x38. Reopen on the
 * render-buffer slot lifetime and the vector normalization schedule.
 */
typedef struct Sentry Sentry;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xC];
    Sentry *first_object;
} Model;

typedef struct {
    char pad00[0x34];
    Vec3 position;
} Marker;

typedef union {
    unsigned int offset;
    Marker *address;
} MarkerReference;

typedef struct {
    MarkerReference marker;
    float period, shift;
    unsigned char fixed_direction, channel_mask;
} Params;

typedef struct {
    Vec3 marker, origin, normal, direction;
    char pad30[0x60];
    void *render_buffer;
    int update_pending;
    float radius;
    unsigned char active;
    char pad9D[3];
    int effect_id;
    float effect_time, period;
    char padAC[4];
    float diameter_squared;
    int target_id;
} State;

struct Sentry {
    char pad00[0x20];
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
    Model *model;
    unsigned char model_index, mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[0x24];
};

extern void **D_001DA984;
extern unsigned int D_001DA194;
extern const char D_001EFC58[];
extern Vec3 D_001EB008;
extern int func_17DFA8(unsigned int mask);
extern void *func_101F18(int alignment, int bytes, int kind, const char *file, int line);
extern void func_13EBB8(unsigned char *object, int previous, int mode);
extern float sqrtf(float square);

static __inline__ void copy3(Vec3 *out, const Vec3 *value)
{
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
}

static __inline__ void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float length_squared(const Vec3 *v)
{
    return (v->x * v->x + v->y * v->y) + v->z * v->z;
}

static __inline__ void normalize(Vec3 *v)
{
    float square = length_squared(v);

    if (!(square < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(square);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int func_13E3B8(Sentry *object)
{
    Params *params = object->params;
    State *state = object->state;
    void **slot;
    float span, shift, diameter;

    if (!func_17DFA8(params->channel_mask))
        return -1;
    slot = &D_001DA984[object - object->model->first_object];
    state->render_buffer = *slot;
    if (state->render_buffer == 0) {
        state->render_buffer = func_101F18(0x10, 0x1200, 0, D_001EFC58, 0x113);
        *slot = state->render_buffer;
    }
    if (state->render_buffer == 0 || params->marker.offset == 0)
        return 0;
    params->marker.address = (Marker *)(D_001DA194 + params->marker.offset);
    copy3(&state->marker, &params->marker.address->position);
    copy3(&state->origin, &object->position);
    state->effect_id = 0;
    state->effect_time = 0.0f;
    shift = params->shift * 30.0f;
    span = params->period * 30.0f;
    params->shift = shift;
    params->period = span;
    if (shift < 0.0f)
        params->shift = span - (0.0f - shift);
    else if (!(span < shift))
        params->shift = (shift - span) + 0.0f;
    if (params->shift > 0.0f)
        state->period = params->period - params->shift;
    else
        state->period = 9.0f;
    state->update_pending = 0;
    state->active = 0;
    state->radius = sqrtf(length_squared(&object->forward));
    diameter = state->radius + state->radius;
    state->diameter_squared = diameter * diameter;
    if (params->fixed_direction) {
        Vec3 toward_marker, side;

        subtract(&toward_marker, &state->marker, &object->position);
        normalize(&toward_marker);
        cross(&side, &toward_marker, &D_001EB008);
        cross(&state->normal, &side, &toward_marker);
        normalize(&state->normal);
        subtract(&state->direction, &state->origin, &state->marker);
        func_13EBB8((unsigned char *)object, object->mode, 1);
    } else {
        subtract(&state->direction, &state->origin, &state->marker);
        normalize(&state->direction);
        cross(&state->normal, &state->direction, &D_001EB008);
        func_13EBB8((unsigned char *)object, object->mode, 2);
    }
    state->target_id = 0;
    return 1;
}
