/* RAC5 role
 * Symbol: func_10C780
 * Name: BuildSmoothedBoneCurve
 * Kind: descriptive
 * Subsystem: Animation / Bone points
 * Confidence: high
 * Behavior: Takes the positions of bones 3 and 9, scales them with the
 *   model, gives the second one the height of the first and moves both to
 *   world space. It writes four points: at one quarter and three quarters of
 *   the way between them, and each of those averaged with the point saved in
 *   the work record, then saves the new pair. It returns a quarter of the
 *   distance, at most 0.25.
 * Evidence: func_07CBF0 returns a bone matrix and func_102DB8 transforms a
 *   point by a matrix; the points saved at 0xA8 are read before they are
 *   replaced. How the four points are drawn is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x10C780; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x10C780 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad_00[0x10];
    float scale;
} Skeleton;

typedef struct {
    char pad_00[0x1C];
    Skeleton *skeleton;
} ModelData;

typedef struct {
    char pad_00[4];
    ModelData *data;
    char pad_08[0x2C];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
} Class;

typedef struct {
    Mat4 transform;
    Class *class_data;
    unsigned char model;
} Actor;

typedef struct {
    char pad_00[0xA8];
    Vec3 near_point;
    Vec3 far_point;
} Work;

extern Mat4 *func_07CBF0(unsigned int bone, int enabled);
extern void func_102DB8(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Average(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Add(out, a, b);
    Scale(out, 0.5f);
}

static __inline__ void ScaleXZ(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    Scale(v, scale);
    return length;
}

static __inline__ const float *MinRef(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Min(float a, float b)
{
    return *MinRef(&a, &b);
}

float func_10C780(Work *work, Vec3 *points, Actor *actor)
{
    Vec3 near_end;
    Vec3 far_end;
    Vec3 direction;
    Skeleton *skeleton = actor->class_data->models[actor->model].data->skeleton;
    Mat4 *bone;
    float step;
    float reach;

    bone = func_07CBF0(3, 1);
    Copy(&near_end, (Vec3 *)&bone->m[12]);
    Scale(&near_end, skeleton->scale);
    bone = func_07CBF0(9, 1);
    far_end.x = bone->m[12];
    far_end.z = bone->m[14];
    ScaleXZ(&far_end, skeleton->scale);
    far_end.y = near_end.y;
    func_102DB8(&near_end, &actor->transform, &near_end);
    func_102DB8(&far_end, &actor->transform, &far_end);
    Subtract(&direction, &far_end, &near_end);
    step = Normalize(&direction) * 0.25f;
    reach = Min(step, 0.25f);
    AddScaled(&points[0], &near_end, &direction, step);
    AddScaled(&points[1], &near_end, &direction, step * 3.0f);
    Average(&points[2], &points[0], &work->near_point);
    Average(&points[3], &points[1], &work->far_point);
    Copy(&work->near_point, &points[0]);
    Copy(&work->far_point, &points[1]);
    return reach;
}
