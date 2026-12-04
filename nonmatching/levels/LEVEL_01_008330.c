/* LEVEL_01.REL:0x008330 initializes a sampled transition between two poses. */
typedef struct {
    float x, y, z;
} Vec3;

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    struct {
        float rotation[4];
        Vec3 position;
        float angle_a, angle_b, length;
    } pose;
    Quadword words[3];
} Pose;

typedef struct {
    Vec3 start;
    Vec3 end;
    char padding_18[8];
    Pose source;
    Pose sample;
    Vec3 previous;
    Vec3 next;
    Vec3 delta;
    float distance;
    float next_distance;
    int index;
    float step;
    int count;
} Transition;

extern float sqrtf(float);
extern float *func_123040(float *, float *);
extern void func_002188(float, float, float, Vec3 *, float *, Vec3 *);
extern void func_008128(Pose *, float, Pose *, Pose *);

static inline void get_point(Vec3 *out, Pose *pose, float *matrix)
{
    func_123040(matrix, pose->pose.rotation);
    func_002188(pose->pose.angle_a, pose->pose.angle_b, pose->pose.length,
                out, matrix, &pose->pose.position);
}

static inline float length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_008330(Transition *out, Pose *start, Pose *end, float density)
{
    float matrix[16];
    Vec3 span;

    get_point(&out->start, start, matrix);
    get_point(&out->end, end, matrix);
    span.x = out->end.x - out->start.x;
    span.y = out->end.y - out->start.y;
    span.z = out->end.z - out->start.z;
    out->index = 0;
    out->count = (int)(length(&span) * density) + 1;
    out->step = 1.0f / (float)out->count;
    out->source.words[0] = start->words[0];
    out->source.words[1] = start->words[1];
    out->source.words[2] = start->words[2];
    out->previous = out->start;
    func_008128(&out->sample, out->step, start, end);
    get_point(&out->next, &out->sample, matrix);

    out->delta.x = out->next.x - out->previous.x;
    out->delta.y = out->next.y - out->previous.y;
    out->delta.z = out->next.z - out->previous.z;
    out->next_distance = length(&out->delta);
    out->distance = out->next_distance;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 556/548 bytes, 117 differing words, first difference +0x0.
 * Remaining work
 * Trace the pose and matrix arguments through the three local helpers and recover the temporary
 * lifetime.
 */
