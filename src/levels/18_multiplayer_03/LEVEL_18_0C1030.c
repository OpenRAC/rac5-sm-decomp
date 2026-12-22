/* RAC5 role
 * Symbol: func_0C1030
 * Name: DrawPartPreview
 * Kind: descriptive
 * Subsystem: Menu / Preview
 * Confidence: medium
 * Behavior: Draws the turning preview of the selected part in a menu. It
 *   advances the preview animation, optionally clears a separate depth area,
 *   advances the turn angle, builds the model matrix from the placement record
 *   of the selected slot, sets a fixed camera and either an orthographic or a
 *   perspective projection, scales the model for the display format and draws
 *   it, and then restores the matrix stacks. Nothing is drawn when no model is
 *   loaded or the preview is off.
 * Evidence: The matrix stack imports MatrixMode, PushMatrix, LookAt, Ortho,
 *   Perspective and Scale show the camera setup, func_079EB8 advances the
 *   model D_0027B140, D_001B3A40 holds the placement records by D_001B3CD8,
 *   D_001B3CD4 and the variant from func_021EB0, and func_0792A8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C1030; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C1030 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float m[16]; } Matrix;

typedef struct {
    char pad00[0x08];
    float scale_u;
    float scale_v;
} Texture;

typedef struct {
    char pad00[0x1C];
    Texture *texture;
    int animator;
} Mesh;

typedef struct {
    char pad00[0x04];
    Mesh *mesh;
} Entry;

typedef struct {
    float x;
    float y;
    float size;
    float height;
    u8 upright;
} Placement;

typedef struct { char pad00[0x20]; int wide; } Display;

extern Entry *D_0027B138;
extern int D_001B3D48;
extern int D_001B3D4C;
extern char D_0027B140[];
extern u8 D_001B3D7C;
extern int D_001B3C98[][5];
extern int D_001B3CD4;
extern int D_001B3CD8;
extern Placement D_001B3A40[][5][2];
extern Matrix D_0027B0F8;
extern Matrix D_001CE200;
extern Matrix D_0027B0B8;
extern float D_001B3D80;
extern float D_001B3D84;
extern float D_001B3D88;
extern float D_001B3D8C;
extern float D_001B3D78;
extern u8 D_001B3D90;
extern u8 D_001B3D91;
extern u8 D_001B3D92;
extern float D_001B3D60[];
extern float D_001B3D50;
extern float D_001B3D54;
extern float D_001B3D58;
extern float D_001B3D5C;
extern Display *D_001A2F34;
extern int D_001F1FE0;

extern void func_079EB8(void *, int, int, float);
extern void func_07CB38(void);
extern void func_07AF88(int);
extern void func_07CB88(void);
extern void func_08EE98(int);
extern void func_08ED58(int, int);
extern void func_08ED60(int, int);
extern void func_08ED68(int, int);
extern void func_08EBE0(int);
extern void func_08EC00(int);
extern void func_08EE80(int, int, int);
extern void func_08EEA0(int, int, int, int, int);
extern void func_090260(int, int, int);
extern void func_090380(int, int);
extern void func_0906D8(int);
extern void func_090888(int);
extern void func_093540(int, int, int, int, int, int);
extern int func_021EB0(int slot, int bank);
extern void func_101F78(Matrix *, float);
extern void func_102008(Matrix *, float);
extern void func_102640(Matrix *, Matrix *, Matrix *);
extern void func_07D4B8(void);
extern void func_08ED78(float, float);
extern void func_020830(void *record, int id, int variant, int index);
extern void func_0792A8(Mesh *, int, int, int, int, int, float, float, float, int, int);
extern float sqrtf(float);
extern void *memset(void *, int, u32);

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix4(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(const Vec3 *eye, const Vec3 *at, const Vec3 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void Gum_Scale(const Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

/* Matrix and vectors that the steps of the preview build one after the other. */
typedef union {
    Matrix lift;
    struct {
        Vec3 eye;
        int pad0C;
        Vec3 at;
        int pad1C;
        Vec3 up;
    } view;
    Vec3 scale;
} PreviewWork;

void func_0C1030(void)
{
    Matrix matrix;
    PreviewWork work;
    Matrix offset;
    Matrix rotation;
    Matrix quarter;
    u16 skipped;
    int id;
    int variant;
    float length;

    if (D_0027B138 == 0 || (D_001B3D48 == 0 && D_001B3D4C == 0))
        return;

    func_079EB8(D_0027B140, 0, 0, 0.033333335f);
    func_07CB38();
    func_07AF88(D_0027B138->mesh->animator);
    func_07CB88();
    func_08EE98(0);
    func_08ED58(1, 1);
    func_08ED60(0, 1);
    func_08ED68(0, 0);
    func_08EBE0(9);
    func_08EBE0(4);
    func_08EBE0(0);
    func_08EE80(6, 0, 255);
    func_08EEA0(0, 2, 3, 0, 0);
    if (D_001B3D7C) {
        func_090260(1, 0, 1);
        func_090380(1, 1);
        func_0906D8(1);
        func_090888(1);
        func_093540(240, 0, 240, 272, 0xff0000, 0);
        func_090380(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001B3C98[D_001B3CD8][D_001B3CD4];
    variant = func_021EB0(id, -1);
    matrix = D_0027B0F8;
    work.lift = D_001CE200;
    offset = D_001CE200;
    matrix = D_001CE200;
    D_001B3D84 += D_001B3D80;
    work.lift.m[12] = D_001B3D88;
    work.lift.m[13] = D_001B3A40[D_001B3CD8][D_001B3CD4][variant].height;
    work.lift.m[14] = D_001B3D8C;
    offset.m[12] = D_001B3A40[D_001B3CD8][D_001B3CD4][variant].x;
    offset.m[13] = D_001B3A40[D_001B3CD8][D_001B3CD4][variant].y;
    offset.m[14] = D_001B3D78;
    if (D_001B3A40[D_001B3CD8][D_001B3CD4][variant].upright) {
        func_101F78(&rotation, D_001B3D84);
        func_102008(&quarter, 1.5707963705062866f);
        func_102640(&matrix, &matrix, &work.lift);
        func_102640(&matrix, &matrix, &quarter);
        func_102640(&matrix, &matrix, &rotation);
    } else {
        func_101F78(&rotation, D_001B3D84);
        func_102640(&matrix, &matrix, &work.lift);
        func_102640(&matrix, &matrix, &rotation);
    }
    func_102640(&matrix, &matrix, &offset);
    Gum_LoadMatrix4(&matrix);

    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    work.view.eye.x = 0.0f;
    work.view.eye.y = 0.0f;
    work.view.eye.z = 4.0f;
    work.view.at.x = 0.0f;
    work.view.at.y = 0.0f;
    work.view.at.z = 0.0f;
    work.view.up.x = 0.0f;
    work.view.up.y = 1.0f;
    work.view.up.z = 0.0f;
    Gum_LookAt(&work.view.eye, &work.view.at, &work.view.up);

    if (D_001B3D90) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001B3D91)
            Gum_Ortho(D_001B3D60[0], D_001B3D60[1], D_001B3D60[2], D_001B3D60[3], D_001B3D60[4], D_001B3D60[5]);
        Gum_StoreMatrix(&D_0027B0B8);
    }
    if (D_001B3D92 && !D_001B3D90) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001B3D50, D_001B3D54, D_001B3D58, D_001B3D5C);
    }
    func_07D4B8();

    {
        Texture *t = D_0027B138->mesh->texture;
        float size = 1.0f;

        if (D_001B3A40[D_001B3CD8][D_001B3CD4][variant].size != 0.0f)
            size = D_001B3A40[D_001B3CD8][D_001B3CD4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001A2F34->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08ED78(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_020830(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0792A8(D_0027B138->mesh, D_001F1FE0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_093540(0, 0, 1, 1, 0xff0000, 0);
    if (D_001B3D90 || D_001B3D92) {
        Gum_MatrixMode(0);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
    }
    Gum_MatrixMode(1);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    Gum_MatrixMode(2);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    func_08EC00(10);
}
