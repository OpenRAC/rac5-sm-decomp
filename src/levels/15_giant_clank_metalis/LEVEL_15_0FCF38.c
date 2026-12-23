/* RAC5 role
 * Symbol: func_0FCF38
 * Name: EvaluatePoseBlends
 * Kind: descriptive
 * Subsystem: Animation / Pose blending
 * Confidence: medium
 * Behavior: Advances a ring of up to three timed blends and builds one pose
 *   from them. Every blend moves its phase on by its rate and stops at one;
 *   the blends older than the newest finished one are dropped from the ring.
 *   Starting from the identity pose, the function evaluates the live blends
 *   from the newest to the oldest with the remaining weight, multiplies each
 *   rotation into the pose and adds each offset.
 * Evidence: func_0E98E8 writes an identity matrix and a zero position, and
 *   func_0EC7A8 is the accepted product of two 3x3 matrices. The accepted
 *   particle spawner calls the function with the transform of a particle and
 *   an animation record. The callbacks of the blends were not examined.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FCF38, LEVEL_21.REL + 0x0FCF38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FCF38 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char rotation[0x24];
    Vec3 position;
} Pose;

typedef struct {
    void (*evaluate)(Pose *out, void *data, float weight);
    float phase;
    float rate;
    char data[0x4C];
} Blend;

typedef struct {
    Blend blends[3];
    unsigned int first;
    int count;
} BlendQueue;

extern void func_0E98E8(Pose *pose);
extern void func_0EC7A8(Pose *out, const Pose *a, const Pose *b);

static __inline__ void AddTo(Vec3 *out, const Vec3 *step)
{
    out->x += step->x;
    out->y += step->y;
    out->z += step->z;
}

void func_0FCF38(Pose *pose, BlendQueue *queue)
{
    int count = queue->count;
    unsigned int first = queue->first;
    int last;
    int i;
    int j;
    float weight;
    Pose step;

    func_0E98E8(pose);
    if (count == 0)
        return;

    last = 0;
    i = 0;
    do {
        Blend *blend = &queue->blends[(first + i) % 3];

        blend->phase += blend->rate;
        if (blend->phase >= 1.0f) {
            blend->phase = 1.0f;
            blend->rate = 0.0f;
            last = i;
        }
        i++;
    } while (i < count);

    first = (first + last) % 3;
    count -= last;
    queue->first = first;
    queue->count = count;

    weight = 1.0f;
    for (j = count - 1; j >= 0; j--) {
        Blend *blend = &queue->blends[(first + j) % 3];

        blend->evaluate(&step, blend->data, weight * blend->phase);
        func_0EC7A8(pose, &step, pose);
        AddTo(&pose->position, &step.position);
        weight *= 1.0f - blend->phase;
    }
}
