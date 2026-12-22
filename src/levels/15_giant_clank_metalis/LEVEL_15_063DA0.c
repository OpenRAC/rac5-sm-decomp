/* RAC5 role
 * Symbol: func_063DA0
 * Name: DrawBodyWithColor
 * Kind: inferred
 * Subsystem: Model rendering
 * Confidence: medium
 * Behavior: Draws an object model with a flat color. It returns 0 without an
 *   object or a pose and 1 when the object has no skin record. Otherwise it
 *   loads the object matrix, sends three light directions, black directional
 *   colors, an ambient value and the color argument as four floats to the
 *   vector unit through the display list, scales the model, draws its mesh
 *   with depth writes off and restores the matrix stack.
 * Evidence: dlib_displist_qw uploads the two matrices at addresses 0x15 and
 *   0x18, two more packets carry the ambient value and the color channels
 *   divided by 255, and func_06CA30 is the mesh draw call shared with
 *   LEVEL_01:0x07F0F0. The names of the vector unit addresses are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x063DA0, LEVEL_21.REL + 0x063DA0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x063DA0 */
typedef unsigned int QW __attribute__((mode(TI)));
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float m[16]; } Matrix;
typedef struct { u32 w[4]; } Tag;

typedef struct {
    char pad00[0x04];
    QW *cur;
    Tag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DoubleBuffer;

typedef struct {
    char pad00[0x10];
    float scale;
} Texture;

typedef struct {
    char pad00[0x1C];
    Texture *texture;
} Mesh;

typedef struct {
    char pad00[0x04];
    Mesh *mesh;
    char pad08[0x34 - 0x08];
} Entry;

typedef struct {
    char pad00[0x04];
    Entry *entries;
} Model;

typedef struct {
    char pad00[0x0C];
    int texture;
} Skin;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char entry;
    char pad45[3];
    Skin *skin;
    char pad4C[4];
    void *pose;
    char pad54[0x74 - 0x54];
    unsigned short alpha;
} Body;

extern DoubleBuffer db_dlist;
extern Tag g_cntTag;
extern Matrix D_0016C540;
extern Vec3 D_00164250;
extern Vec3 D_00164260;
extern Vec3 D_00164270;
extern Vec4 D_00164280;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_Scale(const Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void *memset(void *p, int c, u32 n);

extern void func_081290(int);
extern void func_081388(u32);
extern void func_081520(int);
extern void func_082528(void);
extern void func_083818(int);
extern void func_082A08(int, int);
extern void func_082D60(int);
extern void func_06CA30(Mesh *, void *, int, int, int, int, float, float, float, int, int);

static inline void ClearVec4(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

int func_063DA0(Body *body, u32 color)
{
    Matrix directions;
    Matrix colors;
    Vec3 first;
    Vec3 second;
    Vec3 third;
    Vec4 ambient;
    Vec4 tint;
    Vec3 scale;
    Vec3 size;
    DisplayList *list;
    Texture *texture;
    int texture_id;

    if (!body)
        return 0;
    if (body->skin) {
        if (body->pose) {
            texture_id = body->skin->texture + 3;
            Gum_MatrixMode(2);
            Gum_PushMatrix();
            Gum_LoadMatrix(&body->matrix);
            func_081290(1);
            func_081290(10);
            func_081290(4);
            func_081290(9);
            func_081388(color);
            func_081520(1);

            directions = D_0016C540;
            colors = D_0016C540;
            first = D_00164250;
            second = D_00164260;
            third = D_00164270;
            directions.m[0] = first.x;
            directions.m[4] = first.y;
            directions.m[8] = first.z;
            directions.m[1] = second.x;
            directions.m[5] = second.y;
            directions.m[9] = second.z;
            directions.m[2] = third.x;
            directions.m[6] = third.y;
            directions.m[10] = third.z;
            colors.m[0] = 0.0f;
            colors.m[1] = 0.0f;
            colors.m[2] = 0.0f;
            colors.m[3] = 0.0f;
            colors.m[4] = 0.0f;
            colors.m[5] = 0.0f;
            colors.m[6] = 0.0f;
            colors.m[7] = 0.0f;
            colors.m[8] = 0.0f;
            colors.m[9] = 0.0f;
            colors.m[10] = 0.0f;
            colors.m[11] = 0.0f;
            colors.m[12] = 128.0f;
            colors.m[13] = 128.0f;
            colors.m[14] = 128.0f;
            colors.m[15] = 128.0f;
            list = db_dlist.list;
            dlib_displist_qw(list, 0x15, &directions, 3);
            dlib_displist_qw(list, 0x18, &colors, 4);

            ClearVec4(&ambient);
            ambient.w = 1.0f;
            tint = D_00164280;
            tint.x = (color & 0xFF) / 255.0f;
            tint.y = ((color >> 8) & 0xFF) / 255.0f;
            tint.z = ((color >> 16) & 0xFF) / 255.0f;
            tint.w = ((color >> 24) & 0xFF) / 255.0f;

            *list->tag = g_cntTag;
            list->cur[0] = 0;
            ((u32 *)list->cur)[3] = 0x6C01001C;
            list->cur[1] = *(QW *)&ambient;
            *(unsigned short *)list->tag = 2;
            list->tag = (Tag *)(list->cur + 2);
            list->cur += 3;
            *list->tag = g_cntTag;
            list->cur[0] = 0;
            ((u32 *)list->cur)[3] = 0x6C01001D;
            list->cur[1] = *(QW *)&tint;
            *(unsigned short *)list->tag = 2;
            list->tag = (Tag *)(list->cur + 2);
            list->cur += 3;

            texture = body->model->entries[body->entry].mesh->texture;
            memset(&size, 0, sizeof(size));
            size.x = texture->scale;
            size.y = texture->scale;
            size.z = texture->scale;
            scale = size;
            Gum_Scale(&scale);
            Gum_UpdateMatrix();
            func_082528();
            func_083818(0);
            func_082A08(1, 1);
            func_082D60(0);
            func_06CA30(body->model->entries[body->entry].mesh, body->pose, texture_id, body->alpha, 0, 0, 0.0f, 0.0f, 0.125f, 0, 0);
            func_082D60(1);
            Gum_PopMatrix();
            Gum_UpdateMatrix();
            return 1;
        }
        return 0;
    }
    return 1;
}
