/* RAC5 role
 * Symbol: func_1D9210
 * Name: FollowLinkedTransform
 * Kind: descriptive
 * Subsystem: Moby / Attached object
 * Confidence: high
 * Behavior: When the object is linked to a transform, copies that matrix
 *   into its own, places itself at the local offset of its state in the space
 *   of the link, and scales its axes by the three factors of its state.
 *   Without a link it changes nothing. Returns nothing.
 * Evidence: func_137108 transforms a point by a matrix, func_137828 writes
 *   three scaled unit axes and func_1363B8 multiplies the scale matrix with
 *   the copied one. The link is the pointer at +0x7EC of the state, followed
 *   by the offset and the scale. The class of the object is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1D9210; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1D9210 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef union {
    float elements[16];
    struct {
        Vec4 x;
        Vec4 y;
        Vec4 z;
        Vec4 position;
    } axis;
} Mat4;

typedef struct {
    unsigned char pad00[0x7EC];
    Mat4 *linked_transform;
    Vec3 position;
    Vec3 scale;
} State;

typedef struct {
    Mat4 transform;
    unsigned char pad40[0x18];
    State *state;
} Obj;

extern void func_137108(Vec3 *dst, Mat4 *mat, Vec3 *position);
extern void func_137828(float *a, float *b, float *c, float x, float y, float z);
extern void func_1363B8(Mat4 *dst, Mat4 *first, Mat4 *second);

static __inline__ void SetVec4(Vec4 *v, float x, float y, float z, float w)
{
    v->xyz.x = x;
    v->xyz.y = y;
    v->xyz.z = z;
    v->w = w;
}

static __inline__ void MakeScale(Mat4 *m, const Vec3 *s)
{
    func_137828(&m->elements[0], &m->elements[4], &m->elements[8], s->x, s->y, s->z);
    m->axis.z.w = 0.0f;
    m->axis.y.w = 0.0f;
    m->axis.x.w = 0.0f;
    SetVec4(&m->axis.position, 0.0f, 0.0f, 0.0f, 1.0f);
}

void func_1D9210(Obj *obj)
{
    Mat4 scale;
    State *state = obj->state;
    Mat4 *linked = state->linked_transform;
    Mat4 *transform = &obj->transform;

    if (linked != 0) {
        transform->elements[8] = linked->elements[8];
        transform->elements[9] = linked->elements[9];
        transform->elements[10] = linked->elements[10];
        transform->elements[11] = linked->elements[11];
        transform->elements[0] = linked->elements[0];
        transform->elements[1] = linked->elements[1];
        transform->elements[2] = linked->elements[2];
        transform->elements[3] = linked->elements[3];
        transform->elements[4] = linked->elements[4];
        transform->elements[5] = linked->elements[5];
        transform->elements[6] = linked->elements[6];
        transform->elements[7] = linked->elements[7];
        transform->elements[12] = linked->elements[12];
        transform->elements[13] = linked->elements[13];
        transform->elements[14] = linked->elements[14];
        transform->elements[15] = linked->elements[15];
        func_137108(&transform->axis.position.xyz,
                                                 state->linked_transform, &state->position);
        MakeScale(&scale, &state->scale);
        func_1363B8(transform, &scale, transform);
    }
}
