/* RAC5 role
 * Symbol: func_0D92F0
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
 *   Perspective and Scale show the camera setup, func_08F890 advances the
 *   model D_00344240, D_002196D0 holds the placement records by D_00219968,
 *   D_00219964 and the variant from func_025800, and func_08EC80 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D92F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D92F0 */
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

extern Entry *D_00344238;
extern int D_002199D8;
extern int D_002199DC;
extern char D_00344240[];
extern u8 D_00219A0C;
extern int D_00219928[][5];
extern int D_00219964;
extern int D_00219968;
extern Placement D_002196D0[][5][2];
extern Matrix D_003441F8;
extern Matrix D_0022CD40;
extern Matrix D_003441B8;
extern float D_00219A10;
extern float D_00219A14;
extern float D_00219A18;
extern float D_00219A1C;
extern float D_00219A08;
extern u8 D_00219A20;
extern u8 D_00219A21;
extern u8 D_00219A22;
extern float D_002199F0[];
extern float D_002199E0;
extern float D_002199E4;
extern float D_002199E8;
extern float D_002199EC;
extern Display *D_00208C2C;
extern int D_00252CE0;

extern void func_08F890(void *, int, int, float);
extern void func_092508(void);
extern void func_090958(int);
extern void func_092558(void);
extern void func_0A74D0(int);
extern void func_0A7390(int, int);
extern void func_0A7398(int, int);
extern void func_0A73A0(int, int);
extern void func_0A7220(int);
extern void func_0A7240(int);
extern void func_0A74B8(int, int, int);
extern void func_0A74D8(int, int, int, int, int);
extern void func_0A8900(int, int, int);
extern void func_0A8A20(int, int);
extern void func_0A8D78(int);
extern void func_0A8F28(int);
extern void func_0ABCD0(int, int, int, int, int, int);
extern int func_025800(int slot, int bank);
extern void func_12A118(Matrix *, float);
extern void func_12A1A8(Matrix *, float);
extern void func_12B268(Matrix *, Matrix *, Matrix *);
extern void func_093030(void);
extern void func_0A73B0(float, float);
extern void func_024198(void *record, int id, int variant, int index);
extern void func_08EC80(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D92F0(void)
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

    if (D_00344238 == 0 || (D_002199D8 == 0 && D_002199DC == 0))
        return;

    func_08F890(D_00344240, 0, 0, 0.033333335f);
    func_092508();
    func_090958(D_00344238->mesh->animator);
    func_092558();
    func_0A74D0(0);
    func_0A7390(1, 1);
    func_0A7398(0, 1);
    func_0A73A0(0, 0);
    func_0A7220(9);
    func_0A7220(4);
    func_0A7220(0);
    func_0A74B8(6, 0, 255);
    func_0A74D8(0, 2, 3, 0, 0);
    if (D_00219A0C) {
        func_0A8900(1, 0, 1);
        func_0A8A20(1, 1);
        func_0A8D78(1);
        func_0A8F28(1);
        func_0ABCD0(240, 0, 240, 272, 0xff0000, 0);
        func_0A8A20(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_00219928[D_00219968][D_00219964];
    variant = func_025800(id, -1);
    matrix = D_003441F8;
    work.lift = D_0022CD40;
    offset = D_0022CD40;
    matrix = D_0022CD40;
    D_00219A14 += D_00219A10;
    work.lift.m[12] = D_00219A18;
    work.lift.m[13] = D_002196D0[D_00219968][D_00219964][variant].height;
    work.lift.m[14] = D_00219A1C;
    offset.m[12] = D_002196D0[D_00219968][D_00219964][variant].x;
    offset.m[13] = D_002196D0[D_00219968][D_00219964][variant].y;
    offset.m[14] = D_00219A08;
    if (D_002196D0[D_00219968][D_00219964][variant].upright) {
        func_12A118(&rotation, D_00219A14);
        func_12A1A8(&quarter, 1.5707963705062866f);
        func_12B268(&matrix, &matrix, &work.lift);
        func_12B268(&matrix, &matrix, &quarter);
        func_12B268(&matrix, &matrix, &rotation);
    } else {
        func_12A118(&rotation, D_00219A14);
        func_12B268(&matrix, &matrix, &work.lift);
        func_12B268(&matrix, &matrix, &rotation);
    }
    func_12B268(&matrix, &matrix, &offset);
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

    if (D_00219A20) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00219A21)
            Gum_Ortho(D_002199F0[0], D_002199F0[1], D_002199F0[2], D_002199F0[3], D_002199F0[4], D_002199F0[5]);
        Gum_StoreMatrix(&D_003441B8);
    }
    if (D_00219A22 && !D_00219A20) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_002199E0, D_002199E4, D_002199E8, D_002199EC);
    }
    func_093030();

    {
        Texture *t = D_00344238->mesh->texture;
        float size = 1.0f;

        if (D_002196D0[D_00219968][D_00219964][variant].size != 0.0f)
            size = D_002196D0[D_00219968][D_00219964][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_00208C2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A73B0(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_024198(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_08EC80(D_00344238->mesh, D_00252CE0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0ABCD0(0, 0, 1, 1, 0xff0000, 0);
    if (D_00219A20 || D_00219A22) {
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
    func_0A7240(10);
}
