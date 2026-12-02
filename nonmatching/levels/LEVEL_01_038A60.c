/* USA LEVEL_01.REL:0x038A60. pinned links 1016 of 1044 bytes.
 * 179 differing words, first at +0x0. No matching credit.
 * Check the bone-index binding and alignment evidence for matrix copies at every placement.
 */

typedef struct {
    float values[16];
} Matrix;

typedef struct {
    char reserved[0x10];
    float scale;
} AttachmentScale;

typedef struct {
    char reserved[0x1c];
    AttachmentScale *scale;
} AttachmentData;

typedef struct {
    char reserved[4];
    AttachmentData *attachment;
    char reserved_08[0x18];
    unsigned int id;
    char reserved_24[0x10];
} AttachmentType;

typedef struct {
    char reserved[4];
    AttachmentType *types;
} ObjectClass;

typedef struct {
    Matrix transform;
    ObjectClass *class_data;
    unsigned char type;
} Object;

typedef struct {
    char reserved[0x59c];
    Object *origin;
    Matrix *primary;
    char reserved_5a4[8];
    Matrix *copy;
    char reserved_5b0[0x28];
    Matrix *left;
    Matrix *right;
    char reserved_5e0[4];
    Matrix *center;
    char reserved_5e8[0x3ac];
    float lift;
} Attachments;

extern unsigned int D_001F4714;
extern char *func_08BCC8(unsigned int, int);
extern void func_124138(float *, float);
extern void func_1259F0(float *, float *, float *);
extern void func_125128(Matrix *, Matrix *, const Matrix *);

static __inline__ float attachment_offset(const Object *object)
{
    return object->class_data->types[object->type].id == 0x8d506644u ? -0.25f : -0.1f;
}

static __inline__ void lift_matrix(Matrix *matrix, const Attachments *state)
{
    if (matrix != 0) {
        matrix->values[13] += state->lift;
    }
}

void func_038A60(Attachments *state)
{
    const Matrix *bone = (const Matrix *)func_08BCC8(D_001F4714, 1);

    if (bone != 0) {
        Object *origin = state->origin;
        Matrix pose = *bone;
        float scale = origin->class_data->types[origin->type].attachment->scale->scale;

        pose.values[12] *= scale;
        pose.values[13] *= scale;
        pose.values[14] *= scale;

        if (state->primary != 0) {
            func_125128(state->primary, &pose, &origin->transform);
            if (state->copy != 0) {
                *state->copy = *state->primary;
            }
        } else if (state->left != 0) {
            float rotation[9];
            func_124138(rotation, 0.7853982f);
            func_1259F0(pose.values, pose.values, rotation);
            pose.values[14] += attachment_offset(origin);
            func_125128(state->left, &pose, &state->origin->transform);
        } else if (state->right != 0) {
            float x = pose.values[8];
            float y = pose.values[9];
            float z = pose.values[10];

            pose.values[14] += attachment_offset(origin);
            pose.values[8] = -pose.values[4];
            pose.values[9] = -pose.values[5];
            pose.values[10] = -pose.values[6];
            pose.values[4] = x;
            pose.values[5] = y;
            pose.values[6] = z;
            func_125128(state->right, &pose, &state->origin->transform);
        } else if (state->center != 0) {
            float rotation[9];
            func_124138(rotation, 0.7853982f);
            func_1259F0(pose.values, pose.values, rotation);
            pose.values[14] += attachment_offset(origin);
            func_125128(state->center, &pose, &state->origin->transform);
        }
    }

    lift_matrix(state->primary, state);
    lift_matrix(state->copy, state);
    lift_matrix(state->left, state);
    lift_matrix(state->right, state);
    lift_matrix(state->center, state);
}
