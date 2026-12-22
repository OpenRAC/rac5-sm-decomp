/* RAC5 role
 * Symbol: func_0D49C0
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
 *   Perspective and Scale show the camera setup, func_08B030 advances the
 *   model D_00342640, D_00218A10 holds the placement records by D_00218CA8,
 *   D_00218CA4 and the variant from func_025468, and func_08A420 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D49C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D49C0 */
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

extern Entry *D_00342638;
extern int D_00218D18;
extern int D_00218D1C;
extern char D_00342640[];
extern u8 D_00218D4C;
extern int D_00218C68[][5];
extern int D_00218CA4;
extern int D_00218CA8;
extern Placement D_00218A10[][5][2];
extern Matrix D_003425F8;
extern Matrix D_0022CAC0;
extern Matrix D_003425B8;
extern float D_00218D50;
extern float D_00218D54;
extern float D_00218D58;
extern float D_00218D5C;
extern float D_00218D48;
extern u8 D_00218D60;
extern u8 D_00218D61;
extern u8 D_00218D62;
extern float D_00218D30[];
extern float D_00218D20;
extern float D_00218D24;
extern float D_00218D28;
extern float D_00218D2C;
extern Display *D_002082AC;
extern int D_002510E0;

extern void func_08B030(void *, int, int, float);
extern void func_08DCA8(void);
extern void func_08C0F8(int);
extern void func_08DCF8(void);
extern void func_0A2BC0(int);
extern void func_0A2A80(int, int);
extern void func_0A2A88(int, int);
extern void func_0A2A90(int, int);
extern void func_0A2910(int);
extern void func_0A2930(int);
extern void func_0A2BA8(int, int, int);
extern void func_0A2BC8(int, int, int, int, int);
extern void func_0A3FF0(int, int, int);
extern void func_0A4110(int, int);
extern void func_0A4468(int);
extern void func_0A4618(int);
extern void func_0A73C0(int, int, int, int, int, int);
extern int func_025468(int slot, int bank);
extern void func_127200(Matrix *, float);
extern void func_127290(Matrix *, float);
extern void func_128350(Matrix *, Matrix *, Matrix *);
extern void func_08E7E8(void);
extern void func_0A2AA0(float, float);
extern void func_023C98(void *record, int id, int variant, int index);
extern void func_08A420(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D49C0(void)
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

    if (D_00342638 == 0 || (D_00218D18 == 0 && D_00218D1C == 0))
        return;

    func_08B030(D_00342640, 0, 0, 0.033333335f);
    func_08DCA8();
    func_08C0F8(D_00342638->mesh->animator);
    func_08DCF8();
    func_0A2BC0(0);
    func_0A2A80(1, 1);
    func_0A2A88(0, 1);
    func_0A2A90(0, 0);
    func_0A2910(9);
    func_0A2910(4);
    func_0A2910(0);
    func_0A2BA8(6, 0, 255);
    func_0A2BC8(0, 2, 3, 0, 0);
    if (D_00218D4C) {
        func_0A3FF0(1, 0, 1);
        func_0A4110(1, 1);
        func_0A4468(1);
        func_0A4618(1);
        func_0A73C0(240, 0, 240, 272, 0xff0000, 0);
        func_0A4110(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_00218C68[D_00218CA8][D_00218CA4];
    variant = func_025468(id, -1);
    matrix = D_003425F8;
    work.lift = D_0022CAC0;
    offset = D_0022CAC0;
    matrix = D_0022CAC0;
    D_00218D54 += D_00218D50;
    work.lift.m[12] = D_00218D58;
    work.lift.m[13] = D_00218A10[D_00218CA8][D_00218CA4][variant].height;
    work.lift.m[14] = D_00218D5C;
    offset.m[12] = D_00218A10[D_00218CA8][D_00218CA4][variant].x;
    offset.m[13] = D_00218A10[D_00218CA8][D_00218CA4][variant].y;
    offset.m[14] = D_00218D48;
    if (D_00218A10[D_00218CA8][D_00218CA4][variant].upright) {
        func_127200(&rotation, D_00218D54);
        func_127290(&quarter, 1.5707963705062866f);
        func_128350(&matrix, &matrix, &work.lift);
        func_128350(&matrix, &matrix, &quarter);
        func_128350(&matrix, &matrix, &rotation);
    } else {
        func_127200(&rotation, D_00218D54);
        func_128350(&matrix, &matrix, &work.lift);
        func_128350(&matrix, &matrix, &rotation);
    }
    func_128350(&matrix, &matrix, &offset);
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

    if (D_00218D60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00218D61)
            Gum_Ortho(D_00218D30[0], D_00218D30[1], D_00218D30[2], D_00218D30[3], D_00218D30[4], D_00218D30[5]);
        Gum_StoreMatrix(&D_003425B8);
    }
    if (D_00218D62 && !D_00218D60) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00218D20, D_00218D24, D_00218D28, D_00218D2C);
    }
    func_08E7E8();

    {
        Texture *t = D_00342638->mesh->texture;
        float size = 1.0f;

        if (D_00218A10[D_00218CA8][D_00218CA4][variant].size != 0.0f)
            size = D_00218A10[D_00218CA8][D_00218CA4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_002082AC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A2AA0(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_023C98(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_08A420(D_00342638->mesh, D_002510E0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0A73C0(0, 0, 1, 1, 0xff0000, 0);
    if (D_00218D60 || D_00218D62) {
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
    func_0A2930(10);
}
