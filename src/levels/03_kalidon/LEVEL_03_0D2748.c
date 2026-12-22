/* RAC5 role
 * Symbol: func_0D2748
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
 *   Perspective and Scale show the camera setup, func_088DB8 advances the
 *   model D_00347BC0, D_0021CD90 holds the placement records by D_0021D028,
 *   D_0021D024 and the variant from func_024D70, and func_0881A8 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D2748; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D2748 */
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

extern Entry *D_00347BB8;
extern int D_0021D098;
extern int D_0021D09C;
extern char D_00347BC0[];
extern u8 D_0021D0CC;
extern int D_0021CFE8[][5];
extern int D_0021D024;
extern int D_0021D028;
extern Placement D_0021CD90[][5][2];
extern Matrix D_00347B78;
extern Matrix D_00230CC0;
extern Matrix D_00347B38;
extern float D_0021D0D0;
extern float D_0021D0D4;
extern float D_0021D0D8;
extern float D_0021D0DC;
extern float D_0021D0C8;
extern u8 D_0021D0E0;
extern u8 D_0021D0E1;
extern u8 D_0021D0E2;
extern float D_0021D0B0[];
extern float D_0021D0A0;
extern float D_0021D0A4;
extern float D_0021D0A8;
extern float D_0021D0AC;
extern Display *D_0020C62C;
extern int D_00256660;

extern void func_088DB8(void *, int, int, float);
extern void func_08BA30(void);
extern void func_089E80(int);
extern void func_08BA80(void);
extern void func_0A0940(int);
extern void func_0A0800(int, int);
extern void func_0A0808(int, int);
extern void func_0A0810(int, int);
extern void func_0A0690(int);
extern void func_0A06B0(int);
extern void func_0A0928(int, int, int);
extern void func_0A0948(int, int, int, int, int);
extern void func_0A1D70(int, int, int);
extern void func_0A1E90(int, int);
extern void func_0A21E8(int);
extern void func_0A2398(int);
extern void func_0A5140(int, int, int, int, int, int);
extern int func_024D70(int slot, int bank);
extern void func_1221C0(Matrix *, float);
extern void func_122250(Matrix *, float);
extern void func_123310(Matrix *, Matrix *, Matrix *);
extern void func_08C590(void);
extern void func_0A0820(float, float);
extern void func_0235A0(void *record, int id, int variant, int index);
extern void func_0881A8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D2748(void)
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

    if (D_00347BB8 == 0 || (D_0021D098 == 0 && D_0021D09C == 0))
        return;

    func_088DB8(D_00347BC0, 0, 0, 0.033333335f);
    func_08BA30();
    func_089E80(D_00347BB8->mesh->animator);
    func_08BA80();
    func_0A0940(0);
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0, 255);
    func_0A0948(0, 2, 3, 0, 0);
    if (D_0021D0CC) {
        func_0A1D70(1, 0, 1);
        func_0A1E90(1, 1);
        func_0A21E8(1);
        func_0A2398(1);
        func_0A5140(240, 0, 240, 272, 0xff0000, 0);
        func_0A1E90(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_0021CFE8[D_0021D028][D_0021D024];
    variant = func_024D70(id, -1);
    matrix = D_00347B78;
    work.lift = D_00230CC0;
    offset = D_00230CC0;
    matrix = D_00230CC0;
    D_0021D0D4 += D_0021D0D0;
    work.lift.m[12] = D_0021D0D8;
    work.lift.m[13] = D_0021CD90[D_0021D028][D_0021D024][variant].height;
    work.lift.m[14] = D_0021D0DC;
    offset.m[12] = D_0021CD90[D_0021D028][D_0021D024][variant].x;
    offset.m[13] = D_0021CD90[D_0021D028][D_0021D024][variant].y;
    offset.m[14] = D_0021D0C8;
    if (D_0021CD90[D_0021D028][D_0021D024][variant].upright) {
        func_1221C0(&rotation, D_0021D0D4);
        func_122250(&quarter, 1.5707963705062866f);
        func_123310(&matrix, &matrix, &work.lift);
        func_123310(&matrix, &matrix, &quarter);
        func_123310(&matrix, &matrix, &rotation);
    } else {
        func_1221C0(&rotation, D_0021D0D4);
        func_123310(&matrix, &matrix, &work.lift);
        func_123310(&matrix, &matrix, &rotation);
    }
    func_123310(&matrix, &matrix, &offset);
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

    if (D_0021D0E0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0021D0E1)
            Gum_Ortho(D_0021D0B0[0], D_0021D0B0[1], D_0021D0B0[2], D_0021D0B0[3], D_0021D0B0[4], D_0021D0B0[5]);
        Gum_StoreMatrix(&D_00347B38);
    }
    if (D_0021D0E2 && !D_0021D0E0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0021D0A0, D_0021D0A4, D_0021D0A8, D_0021D0AC);
    }
    func_08C590();

    {
        Texture *t = D_00347BB8->mesh->texture;
        float size = 1.0f;

        if (D_0021CD90[D_0021D028][D_0021D024][variant].size != 0.0f)
            size = D_0021CD90[D_0021D028][D_0021D024][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0020C62C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A0820(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0235A0(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0881A8(D_00347BB8->mesh, D_00256660, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0A5140(0, 0, 1, 1, 0xff0000, 0);
    if (D_0021D0E0 || D_0021D0E2) {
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
    func_0A06B0(10);
}
