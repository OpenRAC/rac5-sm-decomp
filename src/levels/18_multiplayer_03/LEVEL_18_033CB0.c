/* RAC5 role
 * Symbol: func_033CB0
 * Name: PlacePlayerAttachment
 * Kind: descriptive
 * Subsystem: Player / Attachments
 * Confidence: high
 * Behavior: Places the object attached to a player at a bone of the player
 *   body. It copies the bone transform, scales its translation with the model
 *   scale, combines it with the matrix of the body and writes the result into
 *   the attached object, then calls its hook. It does nothing without an
 *   attached object or bone.
 * Evidence: func_07CBF0 returns the matrix of the bone whose index is in
 *   D_001A36D0 and func_102640 multiplies two matrices. The hook func_13DEE8
 *   turns the axes of the attached object, moves it along one of them and
 *   scales them. Which bone the index names is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x033CB0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x033CB0 */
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

extern int D_001A36D0;
extern const Matrix *func_07CBF0(int index, int remap);
extern void func_102640(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_13DEE8(TransformObject *object);

void func_033CB0(Player *player)
{
    const Matrix *template;
    const LinkedObject *linked;
    float scale;
    Matrix transform;

    if (player->destination == 0)
        return;

    template = func_07CBF0(D_001A36D0, 1);
    if (template == 0)
        return;

    linked = player->linked;
    transform = *template;
    scale = linked->model_set->entries[linked->model_index].model->parameters->scale;
    transform.row[3][0] *= scale;
    transform.row[3][1] *= scale;
    transform.row[3][2] *= scale;
    func_102640(&player->destination->matrix, &transform, &linked->matrix);
    func_13DEE8(player->destination);
}
