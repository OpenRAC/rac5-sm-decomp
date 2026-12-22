/* RAC5 role
 * Symbol: func_0699A0
 * Name: DrawMeshDetailLevel
 * Kind: descriptive
 * Subsystem: Renderer / Mesh drawing
 * Confidence: high
 * Behavior: Draws one detail level of a mesh of type 0x10000004; a level
 *   above the last one is replaced by the last. Parts of the sorted list whose
 *   layer bit is set in the layer mask are handed to func_073350 with the
 *   object matrix scaled by 0.01. All other parts with a set layer bit are
 *   queued by func_074038 with their material, the colors and states of the
 *   call, a matrix handle and a depth taken from the view position of the
 *   object.
 * Evidence: The caller chooses the detail level and passes the mesh, the
 *   layer mask and the state values. func_073F40 returns the handle of the
 *   scaled matrix and func_0EADC0 transforms the object position with the view
 *   matrix D_00182760. The names of the single state values are assumed from
 *   their use in func_074038.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0699A0, LEVEL_21.REL + 0x0699A0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0699A0 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned char pad_00[0x12];
    unsigned char layer_12;
    unsigned char pad_13[0xD];
} SortPart;

typedef struct {
    unsigned char pad_00[2];
    unsigned char material_02;
    unsigned char layer_03;
    unsigned int word_04;
    unsigned int word_08;
} Part;

typedef struct {
    unsigned char pad_00[0x68];
    unsigned int flags_68;
    unsigned char pad_6C[0x18];
    unsigned short id_84;
    unsigned char pad_86[0x72];
} Material;

typedef struct {
    unsigned int word_00;
    float scale_04;
    unsigned int word_08;
    unsigned int count_0C;
    Part *parts_10;
    unsigned short sort_count_14;
    unsigned char pad_16[2];
    SortPart *sort_parts_18;
    unsigned char pad_1C[8];
} Model;

typedef struct {
    unsigned int word_00;
    unsigned int count_04;
    Model items_08[1];
} Models;

typedef struct {
    unsigned int word_00;
    unsigned int type_04;
    unsigned int word_08;
    Material *materials_0C;
    unsigned char pad_10[0xC];
    Models *models_1C;
} Mesh;

extern Matrix D_00182760;

extern void func_0ECC60(float *out, int unused, float *in, float x, float y, float z);
extern void func_0EADC0(Vec4 *out, Matrix *m, Vec4 *v);
extern void func_073350(Matrix *m, int part, unsigned char a, unsigned char b, unsigned char c);
extern int func_073F40(void *m);
extern void func_074038(unsigned short matrix, unsigned short id, unsigned short group, unsigned int color,
                        unsigned int option, unsigned int mode, unsigned int flags, unsigned int buffer,
                        unsigned int second, unsigned int first, unsigned char alpha, unsigned char pass,
                        Material *material, unsigned int tint, unsigned int context, unsigned short depth, float scale);

static __inline__ unsigned int LayerBit(unsigned int layer)
{
    return 1 << layer;
}

static __inline__ void Scale(Matrix *out, Matrix *in, float s)
{
    func_0ECC60(out->m, 0, in->m, s, s, s);
}

void func_0699A0(Matrix *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color,
                 unsigned int option, unsigned int mode, unsigned int flags, unsigned int buffer,
                 unsigned char alpha, unsigned char pass, unsigned int tint, unsigned int context,
                 unsigned short group, float factor)
{
    Model *model;
    Matrix sorted;
    Matrix scaled;
    Vec4 view;
    unsigned int bits;
    int matrix;
    unsigned short depth;
    unsigned int i;

    if (mesh->type_04 != 0x10000004) {
        return;
    }
    if (detail >= mesh->models_1C->count_04) {
        detail = mesh->models_1C->count_04 - 1;
    }
    model = &mesh->models_1C->items_08[detail];
    Scale(&sorted, object, 0.01f);
    for (i = 0; i < model->sort_count_14; i++) {
        SortPart *part = &model->sort_parts_18[i];

        if (LayerBit(part->layer_12) & layers) {
            func_073350(&sorted, (int)part, 0, 0, 0xFF);
        }
    }
    Scale(&scaled, object, model->scale_04 * 0.01f);
    bits = mode ? 0 : 2;
    matrix = func_073F40(&scaled);
    func_0EADC0(&view, &D_00182760, (Vec4 *)&object->m[12]);
    depth = 0x2000 - (int)(view.w * 4.0f);
    for (i = 0; i < model->count_0C; i++) {
        Part *part = &model->parts_10[i];

        if (LayerBit(part->layer_03) & layers) {
            func_074038(matrix, mesh->materials_0C[part->material_02].id_84, group, color, option,
                        bits | (mesh->materials_0C[part->material_02].flags_68 & 1), flags, buffer,
                        part->word_08, part->word_04, alpha, pass,
                        &mesh->materials_0C[part->material_02], tint, context, depth,
                        model->scale_04 * 0.01f * factor);
        }
    }
}
