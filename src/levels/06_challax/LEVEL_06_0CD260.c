/* RAC5 role
 * Symbol: func_0CD260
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
 *   Perspective and Scale show the camera setup, func_081DD8 advances the
 *   model D_00319AC0, D_001F3610 holds the placement records by D_001F38A8,
 *   D_001F38A4 and the variant from func_0235A8, and func_0811C8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CD260; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CD260 */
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

extern Entry *D_00319AB8;
extern int D_001F3918;
extern int D_001F391C;
extern char D_00319AC0[];
extern u8 D_001F394C;
extern int D_001F3868[][5];
extern int D_001F38A4;
extern int D_001F38A8;
extern Placement D_001F3610[][5][2];
extern Matrix D_00319A78;
extern Matrix D_00206C40;
extern Matrix D_00319A38;
extern float D_001F3950;
extern float D_001F3954;
extern float D_001F3958;
extern float D_001F395C;
extern float D_001F3948;
extern u8 D_001F3960;
extern u8 D_001F3961;
extern u8 D_001F3962;
extern float D_001F3930[];
extern float D_001F3920;
extern float D_001F3924;
extern float D_001F3928;
extern float D_001F392C;
extern Display *D_001E2EAC;
extern int D_00228560;

extern void func_081DD8(void *, int, int, float);
extern void func_084A50(void);
extern void func_082EA0(int);
extern void func_084AA0(void);
extern void func_09B390(int);
extern void func_09B250(int, int);
extern void func_09B258(int, int);
extern void func_09B260(int, int);
extern void func_09B0E0(int);
extern void func_09B100(int);
extern void func_09B378(int, int, int);
extern void func_09B398(int, int, int, int, int);
extern void func_09C7C0(int, int, int);
extern void func_09C8E0(int, int);
extern void func_09CC38(int);
extern void func_09CDE8(int);
extern void func_09FB90(int, int, int, int, int, int);
extern int func_0235A8(int slot, int bank);
extern void func_11A4E8(Matrix *, float);
extern void func_11A578(Matrix *, float);
extern void func_11B638(Matrix *, Matrix *, Matrix *);
extern void func_0855B0(void);
extern void func_09B270(float, float);
extern void func_021DD8(void *record, int id, int variant, int index);
extern void func_0811C8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0CD260(void)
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

    if (D_00319AB8 == 0 || (D_001F3918 == 0 && D_001F391C == 0))
        return;

    func_081DD8(D_00319AC0, 0, 0, 0.033333335f);
    func_084A50();
    func_082EA0(D_00319AB8->mesh->animator);
    func_084AA0();
    func_09B390(0);
    func_09B250(1, 1);
    func_09B258(0, 1);
    func_09B260(0, 0);
    func_09B0E0(9);
    func_09B0E0(4);
    func_09B0E0(0);
    func_09B378(6, 0, 255);
    func_09B398(0, 2, 3, 0, 0);
    if (D_001F394C) {
        func_09C7C0(1, 0, 1);
        func_09C8E0(1, 1);
        func_09CC38(1);
        func_09CDE8(1);
        func_09FB90(240, 0, 240, 272, 0xff0000, 0);
        func_09C8E0(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001F3868[D_001F38A8][D_001F38A4];
    variant = func_0235A8(id, -1);
    matrix = D_00319A78;
    work.lift = D_00206C40;
    offset = D_00206C40;
    matrix = D_00206C40;
    D_001F3954 += D_001F3950;
    work.lift.m[12] = D_001F3958;
    work.lift.m[13] = D_001F3610[D_001F38A8][D_001F38A4][variant].height;
    work.lift.m[14] = D_001F395C;
    offset.m[12] = D_001F3610[D_001F38A8][D_001F38A4][variant].x;
    offset.m[13] = D_001F3610[D_001F38A8][D_001F38A4][variant].y;
    offset.m[14] = D_001F3948;
    if (D_001F3610[D_001F38A8][D_001F38A4][variant].upright) {
        func_11A4E8(&rotation, D_001F3954);
        func_11A578(&quarter, 1.5707963705062866f);
        func_11B638(&matrix, &matrix, &work.lift);
        func_11B638(&matrix, &matrix, &quarter);
        func_11B638(&matrix, &matrix, &rotation);
    } else {
        func_11A4E8(&rotation, D_001F3954);
        func_11B638(&matrix, &matrix, &work.lift);
        func_11B638(&matrix, &matrix, &rotation);
    }
    func_11B638(&matrix, &matrix, &offset);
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

    if (D_001F3960) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001F3961)
            Gum_Ortho(D_001F3930[0], D_001F3930[1], D_001F3930[2], D_001F3930[3], D_001F3930[4], D_001F3930[5]);
        Gum_StoreMatrix(&D_00319A38);
    }
    if (D_001F3962 && !D_001F3960) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001F3920, D_001F3924, D_001F3928, D_001F392C);
    }
    func_0855B0();

    {
        Texture *t = D_00319AB8->mesh->texture;
        float size = 1.0f;

        if (D_001F3610[D_001F38A8][D_001F38A4][variant].size != 0.0f)
            size = D_001F3610[D_001F38A8][D_001F38A4][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001E2EAC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_09B270(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_021DD8(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0811C8(D_00319AB8->mesh, D_00228560, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_09FB90(0, 0, 1, 1, 0xff0000, 0);
    if (D_001F3960 || D_001F3962) {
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
    func_09B100(10);
}
