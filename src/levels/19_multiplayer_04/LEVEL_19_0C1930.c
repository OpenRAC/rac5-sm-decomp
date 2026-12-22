/* RAC5 role
 * Symbol: func_0C1930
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
 *   Perspective and Scale show the camera setup, func_07AA20 advances the
 *   model D_0027AF40, D_001B3740 holds the placement records by D_001B39D8,
 *   D_001B39D4 and the variant from func_0224A8, and func_079E10 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C1930; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C1930 */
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

extern Entry *D_0027AF38;
extern int D_001B3A48;
extern int D_001B3A4C;
extern char D_0027AF40[];
extern u8 D_001B3A7C;
extern int D_001B3998[][5];
extern int D_001B39D4;
extern int D_001B39D8;
extern Placement D_001B3740[][5][2];
extern Matrix D_0027AEF8;
extern Matrix D_001CDE80;
extern Matrix D_0027AEB8;
extern float D_001B3A80;
extern float D_001B3A84;
extern float D_001B3A88;
extern float D_001B3A8C;
extern float D_001B3A78;
extern u8 D_001B3A90;
extern u8 D_001B3A91;
extern u8 D_001B3A92;
extern float D_001B3A60[];
extern float D_001B3A50;
extern float D_001B3A54;
extern float D_001B3A58;
extern float D_001B3A5C;
extern Display *D_001A2C34;
extern int D_001F1DE0;

extern void func_07AA20(void *, int, int, float);
extern void func_07D6A0(void);
extern void func_07BAF0(int);
extern void func_07D6F0(void);
extern void func_08F718(int);
extern void func_08F5D8(int, int);
extern void func_08F5E0(int, int);
extern void func_08F5E8(int, int);
extern void func_08F460(int);
extern void func_08F480(int);
extern void func_08F700(int, int, int);
extern void func_08F720(int, int, int, int, int);
extern void func_090AE0(int, int, int);
extern void func_090C00(int, int);
extern void func_090F58(int);
extern void func_091108(int);
extern void func_093DC0(int, int, int, int, int, int);
extern int func_0224A8(int slot, int bank);
extern void func_1035E8(Matrix *, float);
extern void func_103678(Matrix *, float);
extern void func_104488(Matrix *, Matrix *, Matrix *);
extern void func_07E020(void);
extern void func_08F5F8(float, float);
extern void func_020E28(void *record, int id, int variant, int index);
extern void func_079E10(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C1930(void)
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

    if (D_0027AF38 == 0 || (D_001B3A48 == 0 && D_001B3A4C == 0))
        return;

    func_07AA20(D_0027AF40, 0, 0, 0.033333335f);
    func_07D6A0();
    func_07BAF0(D_0027AF38->mesh->animator);
    func_07D6F0();
    func_08F718(0);
    func_08F5D8(1, 1);
    func_08F5E0(0, 1);
    func_08F5E8(0, 0);
    func_08F460(9);
    func_08F460(4);
    func_08F460(0);
    func_08F700(6, 0, 255);
    func_08F720(0, 2, 3, 0, 0);
    if (D_001B3A7C) {
        func_090AE0(1, 0, 1);
        func_090C00(1, 1);
        func_090F58(1);
        func_091108(1);
        func_093DC0(240, 0, 240, 272, 0xff0000, 0);
        func_090C00(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001B3998[D_001B39D8][D_001B39D4];
    variant = func_0224A8(id, -1);
    matrix = D_0027AEF8;
    work.lift = D_001CDE80;
    offset = D_001CDE80;
    matrix = D_001CDE80;
    D_001B3A84 += D_001B3A80;
    work.lift.m[12] = D_001B3A88;
    work.lift.m[13] = D_001B3740[D_001B39D8][D_001B39D4][variant].height;
    work.lift.m[14] = D_001B3A8C;
    offset.m[12] = D_001B3740[D_001B39D8][D_001B39D4][variant].x;
    offset.m[13] = D_001B3740[D_001B39D8][D_001B39D4][variant].y;
    offset.m[14] = D_001B3A78;
    if (D_001B3740[D_001B39D8][D_001B39D4][variant].upright) {
        func_1035E8(&rotation, D_001B3A84);
        func_103678(&quarter, 1.5707963705062866f);
        func_104488(&matrix, &matrix, &work.lift);
        func_104488(&matrix, &matrix, &quarter);
        func_104488(&matrix, &matrix, &rotation);
    } else {
        func_1035E8(&rotation, D_001B3A84);
        func_104488(&matrix, &matrix, &work.lift);
        func_104488(&matrix, &matrix, &rotation);
    }
    func_104488(&matrix, &matrix, &offset);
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

    if (D_001B3A90) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001B3A91)
            Gum_Ortho(D_001B3A60[0], D_001B3A60[1], D_001B3A60[2], D_001B3A60[3], D_001B3A60[4], D_001B3A60[5]);
        Gum_StoreMatrix(&D_0027AEB8);
    }
    if (D_001B3A92 && !D_001B3A90) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001B3A50, D_001B3A54, D_001B3A58, D_001B3A5C);
    }
    func_07E020();

    {
        Texture *t = D_0027AF38->mesh->texture;
        float size = 1.0f;

        if (D_001B3740[D_001B39D8][D_001B39D4][variant].size != 0.0f)
            size = D_001B3740[D_001B39D8][D_001B39D4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001A2C34->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08F5F8(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_020E28(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_079E10(D_0027AF38->mesh, D_001F1DE0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_093DC0(0, 0, 1, 1, 0xff0000, 0);
    if (D_001B3A90 || D_001B3A92) {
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
    func_08F480(10);
}
