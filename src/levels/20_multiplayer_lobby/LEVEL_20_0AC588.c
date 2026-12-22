/* RAC5 role
 * Symbol: func_0AC588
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
 *   Perspective and Scale show the camera setup, func_0681A8 advances the
 *   model D_0019E600, D_00114CA0 holds the placement records by D_00114F38,
 *   D_00114F34 and the variant from func_01F568, and func_067598 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AC588; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AC588 */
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

extern Entry *D_0019E5F8;
extern int D_00114FA8;
extern int D_00114FAC;
extern char D_0019E600[];
extern u8 D_00114FDC;
extern int D_00114EF8[][5];
extern int D_00114F34;
extern int D_00114F38;
extern Placement D_00114CA0[][5][2];
extern Matrix D_0019E5B8;
extern Matrix D_0012DD00;
extern Matrix D_0019E578;
extern float D_00114FE0;
extern float D_00114FE4;
extern float D_00114FE8;
extern float D_00114FEC;
extern float D_00114FD8;
extern u8 D_00114FF0;
extern u8 D_00114FF1;
extern u8 D_00114FF2;
extern float D_00114FC0[];
extern float D_00114FB0;
extern float D_00114FB4;
extern float D_00114FB8;
extern float D_00114FBC;
extern Display *D_00104194;
extern int D_001454E0;

extern void func_0681A8(void *, int, int, float);
extern void func_06AE28(void);
extern void func_069278(int);
extern void func_06AE78(void);
extern void func_07A580(int);
extern void func_07A440(int, int);
extern void func_07A448(int, int);
extern void func_07A450(int, int);
extern void func_07A2C8(int);
extern void func_07A2E8(int);
extern void func_07A568(int, int, int);
extern void func_07A588(int, int, int, int, int);
extern void func_07B948(int, int, int);
extern void func_07BA68(int, int);
extern void func_07BDC0(int);
extern void func_07BF70(int);
extern void func_07EC28(int, int, int, int, int, int);
extern int func_01F568(int slot, int bank);
extern void func_0DBD40(Matrix *, float);
extern void func_0DBDD0(Matrix *, float);
extern void func_0DC2B0(Matrix *, Matrix *, Matrix *);
extern void func_06B7A8(void);
extern void func_07A460(float, float);
extern void func_01E008(void *record, int id, int variant, int index);
extern void func_067598(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0AC588(void)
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

    if (D_0019E5F8 == 0 || (D_00114FA8 == 0 && D_00114FAC == 0))
        return;

    func_0681A8(D_0019E600, 0, 0, 0.033333335f);
    func_06AE28();
    func_069278(D_0019E5F8->mesh->animator);
    func_06AE78();
    func_07A580(0);
    func_07A440(1, 1);
    func_07A448(0, 1);
    func_07A450(0, 0);
    func_07A2C8(9);
    func_07A2C8(4);
    func_07A2C8(0);
    func_07A568(6, 0, 255);
    func_07A588(0, 2, 3, 0, 0);
    if (D_00114FDC) {
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(240, 0, 240, 272, 0xff0000, 0);
        func_07BA68(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_00114EF8[D_00114F38][D_00114F34];
    variant = func_01F568(id, -1);
    matrix = D_0019E5B8;
    work.lift = D_0012DD00;
    offset = D_0012DD00;
    matrix = D_0012DD00;
    D_00114FE4 += D_00114FE0;
    work.lift.m[12] = D_00114FE8;
    work.lift.m[13] = D_00114CA0[D_00114F38][D_00114F34][variant].height;
    work.lift.m[14] = D_00114FEC;
    offset.m[12] = D_00114CA0[D_00114F38][D_00114F34][variant].x;
    offset.m[13] = D_00114CA0[D_00114F38][D_00114F34][variant].y;
    offset.m[14] = D_00114FD8;
    if (D_00114CA0[D_00114F38][D_00114F34][variant].upright) {
        func_0DBD40(&rotation, D_00114FE4);
        func_0DBDD0(&quarter, 1.5707963705062866f);
        func_0DC2B0(&matrix, &matrix, &work.lift);
        func_0DC2B0(&matrix, &matrix, &quarter);
        func_0DC2B0(&matrix, &matrix, &rotation);
    } else {
        func_0DBD40(&rotation, D_00114FE4);
        func_0DC2B0(&matrix, &matrix, &work.lift);
        func_0DC2B0(&matrix, &matrix, &rotation);
    }
    func_0DC2B0(&matrix, &matrix, &offset);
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

    if (D_00114FF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00114FF1)
            Gum_Ortho(D_00114FC0[0], D_00114FC0[1], D_00114FC0[2], D_00114FC0[3], D_00114FC0[4], D_00114FC0[5]);
        Gum_StoreMatrix(&D_0019E578);
    }
    if (D_00114FF2 && !D_00114FF0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00114FB0, D_00114FB4, D_00114FB8, D_00114FBC);
    }
    func_06B7A8();

    {
        Texture *t = D_0019E5F8->mesh->texture;
        float size = 1.0f;

        if (D_00114CA0[D_00114F38][D_00114F34][variant].size != 0.0f)
            size = D_00114CA0[D_00114F38][D_00114F34][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_00104194->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_07A460(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_01E008(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_067598(D_0019E5F8->mesh, D_001454E0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_07EC28(0, 0, 1, 1, 0xff0000, 0);
    if (D_00114FF0 || D_00114FF2) {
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
    func_07A2E8(10);
}
