/* RAC5 role
 * Symbol: func_0C1598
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
 *   Perspective and Scale show the camera setup, func_07AFB0 advances the
 *   model D_0026C0C0, D_001A5BC0 holds the placement records by D_001A5E58,
 *   D_001A5E54 and the variant from func_0221E8, and func_07A3A0 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C1598; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C1598 */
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

extern Entry *D_0026C0B8;
extern int D_001A5EC8;
extern int D_001A5ECC;
extern char D_0026C0C0[];
extern u8 D_001A5EFC;
extern int D_001A5E18[][5];
extern int D_001A5E54;
extern int D_001A5E58;
extern Placement D_001A5BC0[][5][2];
extern Matrix D_0026C078;
extern Matrix D_001C0100;
extern Matrix D_0026C038;
extern float D_001A5F00;
extern float D_001A5F04;
extern float D_001A5F08;
extern float D_001A5F0C;
extern float D_001A5EF8;
extern u8 D_001A5F10;
extern u8 D_001A5F11;
extern u8 D_001A5F12;
extern float D_001A5EE0[];
extern float D_001A5ED0;
extern float D_001A5ED4;
extern float D_001A5ED8;
extern float D_001A5EDC;
extern Display *D_001950B4;
extern int D_001E2F60;

extern void func_07AFB0(void *, int, int, float);
extern void func_07DC30(void);
extern void func_07C080(int);
extern void func_07DC80(void);
extern void func_08F380(int);
extern void func_08F240(int, int);
extern void func_08F248(int, int);
extern void func_08F250(int, int);
extern void func_08F0C0(int);
extern void func_08F0E0(int);
extern void func_08F368(int, int, int);
extern void func_08F388(int, int, int, int, int);
extern void func_090748(int, int, int);
extern void func_090868(int, int);
extern void func_090BC0(int);
extern void func_090D70(int);
extern void func_093A28(int, int, int, int, int, int);
extern int func_0221E8(int slot, int bank);
extern void func_102CC0(Matrix *, float);
extern void func_102D50(Matrix *, float);
extern void func_103388(Matrix *, Matrix *, Matrix *);
extern void func_07E5B0(void);
extern void func_08F260(float, float);
extern void func_020B68(void *record, int id, int variant, int index);
extern void func_07A3A0(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C1598(void)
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

    if (D_0026C0B8 == 0 || (D_001A5EC8 == 0 && D_001A5ECC == 0))
        return;

    func_07AFB0(D_0026C0C0, 0, 0, 0.033333335f);
    func_07DC30();
    func_07C080(D_0026C0B8->mesh->animator);
    func_07DC80();
    func_08F380(0);
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F0C0(9);
    func_08F0C0(4);
    func_08F0C0(0);
    func_08F368(6, 0, 255);
    func_08F388(0, 2, 3, 0, 0);
    if (D_001A5EFC) {
        func_090748(1, 0, 1);
        func_090868(1, 1);
        func_090BC0(1);
        func_090D70(1);
        func_093A28(240, 0, 240, 272, 0xff0000, 0);
        func_090868(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001A5E18[D_001A5E58][D_001A5E54];
    variant = func_0221E8(id, -1);
    matrix = D_0026C078;
    work.lift = D_001C0100;
    offset = D_001C0100;
    matrix = D_001C0100;
    D_001A5F04 += D_001A5F00;
    work.lift.m[12] = D_001A5F08;
    work.lift.m[13] = D_001A5BC0[D_001A5E58][D_001A5E54][variant].height;
    work.lift.m[14] = D_001A5F0C;
    offset.m[12] = D_001A5BC0[D_001A5E58][D_001A5E54][variant].x;
    offset.m[13] = D_001A5BC0[D_001A5E58][D_001A5E54][variant].y;
    offset.m[14] = D_001A5EF8;
    if (D_001A5BC0[D_001A5E58][D_001A5E54][variant].upright) {
        func_102CC0(&rotation, D_001A5F04);
        func_102D50(&quarter, 1.5707963705062866f);
        func_103388(&matrix, &matrix, &work.lift);
        func_103388(&matrix, &matrix, &quarter);
        func_103388(&matrix, &matrix, &rotation);
    } else {
        func_102CC0(&rotation, D_001A5F04);
        func_103388(&matrix, &matrix, &work.lift);
        func_103388(&matrix, &matrix, &rotation);
    }
    func_103388(&matrix, &matrix, &offset);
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

    if (D_001A5F10) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001A5F11)
            Gum_Ortho(D_001A5EE0[0], D_001A5EE0[1], D_001A5EE0[2], D_001A5EE0[3], D_001A5EE0[4], D_001A5EE0[5]);
        Gum_StoreMatrix(&D_0026C038);
    }
    if (D_001A5F12 && !D_001A5F10) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001A5ED0, D_001A5ED4, D_001A5ED8, D_001A5EDC);
    }
    func_07E5B0();

    {
        Texture *t = D_0026C0B8->mesh->texture;
        float size = 1.0f;

        if (D_001A5BC0[D_001A5E58][D_001A5E54][variant].size != 0.0f)
            size = D_001A5BC0[D_001A5E58][D_001A5E54][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001950B4->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08F260(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_020B68(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_07A3A0(D_0026C0B8->mesh, D_001E2F60, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_093A28(0, 0, 1, 1, 0xff0000, 0);
    if (D_001A5F10 || D_001A5F12) {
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
    func_08F0E0(10);
}
