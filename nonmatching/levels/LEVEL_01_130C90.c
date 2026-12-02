/* LEVEL_01:0x130C90 -- build two points from animated bones and average
   them with the saved endpoints. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad00[0x10];
    float scale;
} Scale;

typedef struct {
    char pad00[0x1c];
    Scale *scale;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[0x2c];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
} Class;

typedef struct {
    Mat4 transform;
    Class *class_data;
    unsigned char model_index;
} Obj;

typedef struct {
    char pad00[0xa8];
    Vec3 first;
    Vec3 second;
} Previous;

extern char *ANIM_GetBoneMatrix__FUib(unsigned int index, int enabled) __asm__("func_08BCC8");
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *dst, Mat4 *mat, Vec3 *v)
    __asm__("func_125E78");
extern float sqrtf(float x);

static __inline__ void ScaleVec(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

float func_130C90(Previous *previous, Vec3 *points, Obj *obj)
{
    Vec3 first __attribute__((aligned(16)));
    Vec3 second __attribute__((aligned(16)));
    Vec3 delta __attribute__((aligned(16)));
    Scale *scale = obj->class_data->entries[obj->model_index].model->scale;
    Mat4 *bone;
    float length, scaled, cap, distance, far_distance;

    bone = (Mat4 *)ANIM_GetBoneMatrix__FUib(3, 1);
    first.x = bone->m[12];
    first.y = bone->m[13];
    first.z = bone->m[14];
    ScaleVec(&first, scale->scale);

    bone = (Mat4 *)ANIM_GetBoneMatrix__FUib(9, 1);
    second.x = bone->m[12];
    second.y = first.y;
    second.z = bone->m[14];
    second.x *= scale->scale;
    second.z *= scale->scale;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&first, &obj->transform, &first);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&second, &obj->transform, &second);

    delta.x = second.x - first.x;
    delta.y = second.y - first.y;
    delta.z = second.z - first.z;
    length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (length < 2.384185791015625e-7f) {
        length = 0.0f;
    } else {
        length = sqrtf(length);
        ScaleVec(&delta, 1.0f / length);
    }

    scaled = length * 0.25f;
    cap = 0.25f;
    distance = *(scaled < cap ? &scaled : &cap);
    far_distance = scaled * 3.0f;
    points[0].x = first.x + delta.x * scaled;
    points[0].y = first.y + delta.y * scaled;
    points[0].z = first.z + delta.z * scaled;
    points[1].x = first.x + delta.x * far_distance;
    points[1].y = first.y + delta.y * far_distance;
    points[1].z = first.z + delta.z * far_distance;

    points[2].x = points[0].x + previous->first.x;
    points[2].y = points[0].y + previous->first.y;
    points[2].z = points[0].z + previous->first.z;
    ScaleVec(&points[2], 0.5f);
    points[3].x = points[1].x + previous->second.x;
    points[3].y = points[1].y + previous->second.y;
    points[3].z = points[1].z + previous->second.z;
    ScaleVec(&points[3], 0.5f);
    previous->first.x = points[0].x;
    previous->first.y = points[0].y;
    previous->first.z = points[0].z;
    previous->second.x = points[1].x;
    previous->second.y = points[1].y;
    previous->second.z = points[1].z;
    return distance;
}

/* Isolated link at LEVEL_01.REL 0x130C90 with pinned / gnu-ee-trial:
 * 804 of 856 bytes, 157 differing words, first at +0x4.
 * Check that the second bone component pair uses one local scale load and
 * reconcile register/live ranges for the two bone matrices; prove analogous
 * data and call bindings across all 17 placements.
 */
