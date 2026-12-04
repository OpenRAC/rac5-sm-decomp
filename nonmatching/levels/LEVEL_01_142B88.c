/* USA LEVEL_01:142B88 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 888 of 880 bytes, 220 differing words from +0x0.
 * Reopen after reconciling the slot flag getter's return contract and
 * recovering the original fieldwise matrix-copy schedule.
 */

/* Armor pickup setup. The two serialized offsets are resolved in place. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    Matrix matrix;
    void *kind;
} Attachment;

typedef union {
    unsigned int offset;
    Attachment *object;
} AttachmentRef;

typedef struct {
    char pad_00[0x14];
    AttachmentRef anchor;
    AttachmentRef transform;
    unsigned int rank;
} Config;

typedef struct {
    char pad_00[0x20];
    int kind;
    char pad_24[0x10];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *models;
} Model;

typedef struct {
    char pad_00[0x30];
    Matrix matrix;
    float anchor[3];
    float elapsed;
    float speed;
    float phase;
} State;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    unsigned char pad_45;
    unsigned char kind;
    char pad_47[0x54 - 0x47];
    Config *config;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char opacity;
    unsigned char opacity_target;
} Obj;

typedef struct {
    char pad_00[0x30];
    float position[3];
} ModelObject;

typedef struct {
    char pad_00[0x1C78];
    unsigned int rank;
} Session;

extern char *D_00206D94;
extern Session *D_001F3FAC;
extern char D_00206920[];
extern int func_0187D0(int value);
extern unsigned int func_000870(int value);
extern int func_000520(int index);
extern void func_104CA8(void *state, void *params, int count);

static __inline__ int resolve_attachment(AttachmentRef *ref)
{
    if (ref->offset != 0) {
        Attachment *attachment = (Attachment *)(D_00206D94 + ref->offset);

        if (attachment->kind != 0) {
            ref->object = attachment;
            return 1;
        }
        ref->object = 0;
    }
    return 0;
}

static __inline__ void copy_row(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void copy_matrix(Matrix *out, const Matrix *in)
{
    copy_row(&out->row[2], &in->row[2]);
    copy_row(&out->row[0], &in->row[0]);
    copy_row(&out->row[1], &in->row[1]);
    copy_row(&out->row[3], &in->row[3]);
}

static __inline__ void scale_basis(Vec4 *row)
{
    row->x *= 1.5f;
    row->y *= 1.5f;
    row->z *= 1.5f;
}

int func_142B88(Obj *obj)
{
    Config *config = obj->config;
    State *state = obj->state;

    if (resolve_attachment(&config->transform))
        copy_matrix(&state->matrix, &config->transform.object->matrix);
    else
        copy_matrix(&state->matrix, &obj->matrix);

    if (resolve_attachment(&config->anchor)) {
        Attachment *attachment = config->anchor.object;
        ModelObject *model_object;
        float dx, dy, dz;

        state->anchor[0] = attachment->matrix.row[3].x;
        state->anchor[1] = attachment->matrix.row[3].y;
        state->anchor[2] = attachment->matrix.row[3].z;
        model_object = (ModelObject *)func_0187D0((int)attachment);
        dx = state->anchor[0] - model_object->position[0];
        dy = state->anchor[1] - model_object->position[1];
        dz = state->anchor[2] - model_object->position[2];
        obj->matrix.row[3].x += dx;
        obj->matrix.row[3].y += dy;
        obj->matrix.row[3].z += dz;
        obj->flags |= 0x20;
    }

    obj->kind = func_000870(obj->model->models[obj->model_index].kind);
    if (obj->kind == 28)
        return 0;
    if (func_000520(obj->kind) != 0)
        return -1;
    if (D_001F3FAC->rank < config->rank)
        return -1;

    obj->opacity_target = 40;
    obj->opacity = 40;
    obj->flags |= 0x4000;
    state->elapsed = 0.0f;
    state->speed = 0.0f;
    state->phase = 0.0f;
    func_104CA8(state, D_00206920, 2);
    scale_basis(&obj->matrix.row[0]);
    scale_basis(&obj->matrix.row[1]);
    scale_basis(&obj->matrix.row[2]);
    return 1;
}
