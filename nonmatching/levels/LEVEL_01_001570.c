/* Blend the previous camera pose into the active transition.
 *
 * The qualified divide-padding profile links all 464 bytes in USA Pokitaru.
 * The first difference at the other placements is a local call relocation
 * at +0x84 or +0xdc. The same object links all twenty bodies when each original
 * local call target is supplied. Reopen with public resolver support for
 * these targets and a review of the matrix-to-quaternion call contract.
 */
typedef struct {
    float axis[3][4];
    float translation[4];
} CameraMatrix;
typedef struct {
    float x, y, z, w;
} Quaternion;

typedef CameraMatrix *(*CameraUpdate)(float *, float *, int, void *);

typedef struct {
    CameraMatrix pose;
    float progress;
    float step;
    CameraUpdate previous;
    void *previous_context;
    float translation[3];
    Quaternion target_rotation;
} CameraTransition;

extern void func_001088(int system, CameraUpdate update, void *context);
extern void func_123068(Quaternion *rotation, const CameraMatrix *pose);
extern void func_122D10(Quaternion *rotation, const Quaternion *from,
                       const Quaternion *to, float weight);
extern void func_122ED8(CameraMatrix *pose, const Quaternion *rotation);

static __inline__ void blend_position(float *out, const float *from,
                                      const float *to, float weight)
{
    float remaining = 1.0f - weight;

    out[0] = from[0] * remaining + to[0] * weight;
    out[1] = from[1] * remaining + to[1] * weight;
    out[2] = from[2] * remaining + to[2] * weight;
}

CameraMatrix *func_001570(float *first, float *second, int system, void *context)
{
    CameraTransition *transition = context;
    float previous_first = *first;
    float previous_second = *second;
    CameraMatrix *previous = transition->previous(&previous_first, &previous_second,
                                                   system, transition->previous_context);
    Quaternion previous_rotation;
    Quaternion rotation;
    float alpha;
    float time;

    if (previous == 0 || transition->progress <= 0.0f) {
        func_001088(system, transition->previous, transition->previous_context);
        return previous;
    }

    time = transition->progress;
    if (time < 0.5f) {
        alpha = (time + time) * time;
    } else {
        float inverse = 1.0f - time;
        alpha = 1.0f - (inverse + inverse) * inverse;
    }
    func_123068(&previous_rotation, previous);
    func_122D10(&rotation, &previous_rotation, &transition->target_rotation, alpha);
    func_122ED8(&transition->pose, &rotation);

    blend_position(transition->pose.translation, previous->translation,
                   transition->translation, alpha);
    *first = (*first - previous_first) * alpha + previous_first;
    *second = (*second - previous_second) * alpha + previous_second;
    transition->progress += transition->step;
    return &transition->pose;
}
