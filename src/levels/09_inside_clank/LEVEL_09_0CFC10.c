/* RAC5 role
 * Symbol: func_0CFC10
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
 *   Perspective and Scale show the camera setup, func_085918 advances the
 *   model D_003144C0, D_001EE510 holds the placement records by D_001EE7A8,
 *   D_001EE7A4 and the variant from func_024198, and func_084D08 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CFC10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CFC10 */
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

extern Entry *D_003144B8;
extern int D_001EE818;
extern int D_001EE81C;
extern char D_003144C0[];
extern u8 D_001EE84C;
extern int D_001EE768[][5];
extern int D_001EE7A4;
extern int D_001EE7A8;
extern Placement D_001EE510[][5][2];
extern Matrix D_00314478;
extern Matrix D_002019C0;
extern Matrix D_00314438;
extern float D_001EE850;
extern float D_001EE854;
extern float D_001EE858;
extern float D_001EE85C;
extern float D_001EE848;
extern u8 D_001EE860;
extern u8 D_001EE861;
extern u8 D_001EE862;
extern float D_001EE830[];
extern float D_001EE820;
extern float D_001EE824;
extern float D_001EE828;
extern float D_001EE82C;
extern Display *D_001DDDAC;
extern int D_00222F60;

extern void func_085918(void *, int, int, float);
extern void func_088590(void);
extern void func_0869E0(int);
extern void func_0885E0(void);
extern void func_09DE70(int);
extern void func_09DD30(int, int);
extern void func_09DD38(int, int);
extern void func_09DD40(int, int);
extern void func_09DBC0(int);
extern void func_09DBE0(int);
extern void func_09DE58(int, int, int);
extern void func_09DE78(int, int, int, int, int);
extern void func_09F2A0(int, int, int);
extern void func_09F3C0(int, int);
extern void func_09F718(int);
extern void func_09F8C8(int);
extern void func_0A2670(int, int, int, int, int, int);
extern int func_024198(int slot, int bank);
extern void func_11D2C0(Matrix *, float);
extern void func_11D350(Matrix *, float);
extern void func_11E410(Matrix *, Matrix *, Matrix *);
extern void func_0890B8(void);
extern void func_09DD50(float, float);
extern void func_0229C8(void *record, int id, int variant, int index);
extern void func_084D08(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0CFC10(void)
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

    if (D_003144B8 == 0 || (D_001EE818 == 0 && D_001EE81C == 0))
        return;

    func_085918(D_003144C0, 0, 0, 0.033333335f);
    func_088590();
    func_0869E0(D_003144B8->mesh->animator);
    func_0885E0();
    func_09DE70(0);
    func_09DD30(1, 1);
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    func_09DBC0(9);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 255);
    func_09DE78(0, 2, 3, 0, 0);
    if (D_001EE84C) {
        func_09F2A0(1, 0, 1);
        func_09F3C0(1, 1);
        func_09F718(1);
        func_09F8C8(1);
        func_0A2670(240, 0, 240, 272, 0xff0000, 0);
        func_09F3C0(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001EE768[D_001EE7A8][D_001EE7A4];
    variant = func_024198(id, -1);
    matrix = D_00314478;
    work.lift = D_002019C0;
    offset = D_002019C0;
    matrix = D_002019C0;
    D_001EE854 += D_001EE850;
    work.lift.m[12] = D_001EE858;
    work.lift.m[13] = D_001EE510[D_001EE7A8][D_001EE7A4][variant].height;
    work.lift.m[14] = D_001EE85C;
    offset.m[12] = D_001EE510[D_001EE7A8][D_001EE7A4][variant].x;
    offset.m[13] = D_001EE510[D_001EE7A8][D_001EE7A4][variant].y;
    offset.m[14] = D_001EE848;
    if (D_001EE510[D_001EE7A8][D_001EE7A4][variant].upright) {
        func_11D2C0(&rotation, D_001EE854);
        func_11D350(&quarter, 1.5707963705062866f);
        func_11E410(&matrix, &matrix, &work.lift);
        func_11E410(&matrix, &matrix, &quarter);
        func_11E410(&matrix, &matrix, &rotation);
    } else {
        func_11D2C0(&rotation, D_001EE854);
        func_11E410(&matrix, &matrix, &work.lift);
        func_11E410(&matrix, &matrix, &rotation);
    }
    func_11E410(&matrix, &matrix, &offset);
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

    if (D_001EE860) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001EE861)
            Gum_Ortho(D_001EE830[0], D_001EE830[1], D_001EE830[2], D_001EE830[3], D_001EE830[4], D_001EE830[5]);
        Gum_StoreMatrix(&D_00314438);
    }
    if (D_001EE862 && !D_001EE860) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001EE820, D_001EE824, D_001EE828, D_001EE82C);
    }
    func_0890B8();

    {
        Texture *t = D_003144B8->mesh->texture;
        float size = 1.0f;

        if (D_001EE510[D_001EE7A8][D_001EE7A4][variant].size != 0.0f)
            size = D_001EE510[D_001EE7A8][D_001EE7A4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001DDDAC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_09DD50(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0229C8(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_084D08(D_003144B8->mesh, D_00222F60, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0A2670(0, 0, 1, 1, 0xff0000, 0);
    if (D_001EE860 || D_001EE862) {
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
    func_09DBE0(10);
}
