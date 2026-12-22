/* RAC5 role
 * Symbol: func_0C2058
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
 *   Perspective and Scale show the camera setup, func_07A538 advances the
 *   model D_0027ADC0, D_001B25C0 holds the placement records by D_001B2858,
 *   D_001B2854 and the variant from func_022868, and func_079928 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C2058; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C2058 */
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

extern Entry *D_0027ADB8;
extern int D_001B28C8;
extern int D_001B28CC;
extern char D_0027ADC0[];
extern u8 D_001B28FC;
extern int D_001B2818[][5];
extern int D_001B2854;
extern int D_001B2858;
extern Placement D_001B25C0[][5][2];
extern Matrix D_0027AD78;
extern Matrix D_001CCC80;
extern Matrix D_0027AD38;
extern float D_001B2900;
extern float D_001B2904;
extern float D_001B2908;
extern float D_001B290C;
extern float D_001B28F8;
extern u8 D_001B2910;
extern u8 D_001B2911;
extern u8 D_001B2912;
extern float D_001B28E0[];
extern float D_001B28D0;
extern float D_001B28D4;
extern float D_001B28D8;
extern float D_001B28DC;
extern Display *D_001A1AB4;
extern int D_001F1C60;

extern void func_07A538(void *, int, int, float);
extern void func_07D1B8(void);
extern void func_07B608(int);
extern void func_07D208(void);
extern void func_08FE88(int);
extern void func_08FD48(int, int);
extern void func_08FD50(int, int);
extern void func_08FD58(int, int);
extern void func_08FBC8(int);
extern void func_08FBE8(int);
extern void func_08FE70(int, int, int);
extern void func_08FE90(int, int, int, int, int);
extern void func_091250(int, int, int);
extern void func_091370(int, int);
extern void func_0916C8(int);
extern void func_091878(int);
extern void func_094530(int, int, int, int, int, int);
extern int func_022868(int slot, int bank);
extern void func_1036B0(Matrix *, float);
extern void func_103740(Matrix *, float);
extern void func_103D78(Matrix *, Matrix *, Matrix *);
extern void func_07DB70(void);
extern void func_08FD68(float, float);
extern void func_0211E8(void *record, int id, int variant, int index);
extern void func_079928(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C2058(void)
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

    if (D_0027ADB8 == 0 || (D_001B28C8 == 0 && D_001B28CC == 0))
        return;

    func_07A538(D_0027ADC0, 0, 0, 0.033333335f);
    func_07D1B8();
    func_07B608(D_0027ADB8->mesh->animator);
    func_07D208();
    func_08FE88(0);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 255);
    func_08FE90(0, 2, 3, 0, 0);
    if (D_001B28FC) {
        func_091250(1, 0, 1);
        func_091370(1, 1);
        func_0916C8(1);
        func_091878(1);
        func_094530(240, 0, 240, 272, 0xff0000, 0);
        func_091370(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001B2818[D_001B2858][D_001B2854];
    variant = func_022868(id, -1);
    matrix = D_0027AD78;
    work.lift = D_001CCC80;
    offset = D_001CCC80;
    matrix = D_001CCC80;
    D_001B2904 += D_001B2900;
    work.lift.m[12] = D_001B2908;
    work.lift.m[13] = D_001B25C0[D_001B2858][D_001B2854][variant].height;
    work.lift.m[14] = D_001B290C;
    offset.m[12] = D_001B25C0[D_001B2858][D_001B2854][variant].x;
    offset.m[13] = D_001B25C0[D_001B2858][D_001B2854][variant].y;
    offset.m[14] = D_001B28F8;
    if (D_001B25C0[D_001B2858][D_001B2854][variant].upright) {
        func_1036B0(&rotation, D_001B2904);
        func_103740(&quarter, 1.5707963705062866f);
        func_103D78(&matrix, &matrix, &work.lift);
        func_103D78(&matrix, &matrix, &quarter);
        func_103D78(&matrix, &matrix, &rotation);
    } else {
        func_1036B0(&rotation, D_001B2904);
        func_103D78(&matrix, &matrix, &work.lift);
        func_103D78(&matrix, &matrix, &rotation);
    }
    func_103D78(&matrix, &matrix, &offset);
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

    if (D_001B2910) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001B2911)
            Gum_Ortho(D_001B28E0[0], D_001B28E0[1], D_001B28E0[2], D_001B28E0[3], D_001B28E0[4], D_001B28E0[5]);
        Gum_StoreMatrix(&D_0027AD38);
    }
    if (D_001B2912 && !D_001B2910) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001B28D0, D_001B28D4, D_001B28D8, D_001B28DC);
    }
    func_07DB70();

    {
        Texture *t = D_0027ADB8->mesh->texture;
        float size = 1.0f;

        if (D_001B25C0[D_001B2858][D_001B2854][variant].size != 0.0f)
            size = D_001B25C0[D_001B2858][D_001B2854][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001A1AB4->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08FD68(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0211E8(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_079928(D_0027ADB8->mesh, D_001F1C60, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_094530(0, 0, 1, 1, 0xff0000, 0);
    if (D_001B2910 || D_001B2912) {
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
    func_08FBE8(10);
}
