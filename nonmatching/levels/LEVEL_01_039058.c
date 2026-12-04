/* USA LEVEL_01.REL:0x039058, 292 bytes.
 * Copies a template transform, scales its translation and composes it with
 * the linked object's matrix. The post-transform hook operates on the
 * destination object in multiplayer modules.
 * Pinned GNU EE -O2 -G0 links the complete representative body exactly.
 * Reopen after the template index and three call bindings are reviewed
 * across modules. The other 17 default links differ from +0x18.
 */

typedef struct {
    float row[4][4];
} Matrix;

typedef struct {
    unsigned char pad_00[0x10];
    float scale;
} ModelScale;

typedef struct {
    unsigned char pad_00[0x1C];
    const ModelScale *parameters;
} Model;

typedef struct {
    unsigned char pad_00[4];
    const Model *model;
    unsigned char pad_08[0x2C];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    const ModelEntry *entries;
} ModelSet;

typedef struct {
    Matrix matrix;
    const ModelSet *model_set;
    unsigned char model_index;
} LinkedObject;

typedef struct {
    Matrix matrix;
} TransformObject;

typedef struct {
    unsigned char pad_00[0x59C];
    const LinkedObject *linked;
    unsigned char pad_5a0[0x40];
    TransformObject *destination;
} Player;

extern int D_001F4718;
extern const Matrix *func_08BCC8(int index, int remap);
extern void func_125128(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_135E58(TransformObject *object);

void func_039058(Player *player)
{
    const Matrix *template;
    const LinkedObject *linked;
    float scale;
    Matrix transform;

    if (player->destination == 0)
        return;

    template = func_08BCC8(D_001F4718, 1);
    if (template == 0)
        return;

    linked = player->linked;
    transform = *template;
    scale = linked->model_set->entries[linked->model_index].model->parameters->scale;
    transform.row[3][0] *= scale;
    transform.row[3][1] *= scale;
    transform.row[3][2] *= scale;
    func_125128(&player->destination->matrix, &transform, &linked->matrix);
    func_135E58(player->destination);
}
