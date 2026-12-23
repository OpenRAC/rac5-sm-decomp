/* RAC5 role
 * Symbol: func_001590
 * Name: UpdateCameraTransition
 * Kind: descriptive
 * Subsystem: Camera / Transitions
 * Confidence: high
 * Behavior: Camera update callback that blends from the previous camera to a
 *   stored pose with an ease in and ease out weight. It blends rotation,
 *   position and the two values passed by address, adds the step to the
 *   progress and returns the blended pose. When there is no previous pose or
 *   the progress is not above 0, it gives the slot back to the previous
 *   callback.
 * Evidence: It calls the stored previous callback and restores it with
 *   func_001088. func_134380 and func_134218 convert between matrix and
 *   quaternion and func_134050 blends the two rotations. Which camera values
 *   the two floats are is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x001590; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x001590 */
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
extern void func_134380(Quaternion *rotation, const CameraMatrix *pose);
extern void func_134050(Quaternion *rotation, const Quaternion *from,
                       const Quaternion *to, float weight);
extern void func_134218(CameraMatrix *pose, const Quaternion *rotation);

static __inline__ void BlendPosition(float *out, const float *from,
                                      const float *to, float weight)
{
    float remaining = 1.0f - weight;

    out[0] = from[0] * remaining + to[0] * weight;
    out[1] = from[1] * remaining + to[1] * weight;
    out[2] = from[2] * remaining + to[2] * weight;
}

CameraMatrix *func_001590(float *first, float *second, int system, void *context)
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
    func_134380(&previous_rotation, previous);
    func_134050(&rotation, &previous_rotation, &transition->target_rotation, alpha);
    func_134218(&transition->pose, &rotation);

    BlendPosition(transition->pose.translation, previous->translation,
                   transition->translation, alpha);
    *first = (*first - previous_first) * alpha + previous_first;
    *second = (*second - previous_second) * alpha + previous_second;
    transition->progress += transition->step;
    return &transition->pose;
}
