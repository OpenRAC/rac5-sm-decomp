/* RAC5 role
 * Symbol: func_0B2FA0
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
 *   Perspective and Scale show the camera setup, func_06D640 advances the
 *   model D_00244580, D_00159390 holds the placement records by D_00159628,
 *   D_00159624 and the variant from func_01F208, and func_06CA30 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B2FA0, LEVEL_21.REL + 0x0B2FA0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B2FA0 */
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

extern Entry *D_00244578;
extern int D_00159698;
extern int D_0015969C;
extern char D_00244580[];
extern u8 D_001596CC;
extern int D_001595E8[][5];
extern int D_00159624;
extern int D_00159628;
extern Placement D_00159390[][5][2];
extern Matrix D_00244538;
extern Matrix D_0016C540;
extern Matrix D_002444F8;
extern float D_001596D0;
extern float D_001596D4;
extern float D_001596D8;
extern float D_001596DC;
extern float D_001596C8;
extern u8 D_001596E0;
extern u8 D_001596E1;
extern u8 D_001596E2;
extern float D_001596B0[];
extern float D_001596A0;
extern float D_001596A4;
extern float D_001596A8;
extern float D_001596AC;
extern Display *D_00148C2C;
extern int D_00183860;

extern void func_06D640(void *, int, int, float);
extern void func_0702B8(void);
extern void func_06E708(int);
extern void func_070308(void);
extern void func_081520(int);
extern void func_0813E0(int, int);
extern void func_0813E8(int, int);
extern void func_0813F0(int, int);
extern void func_081270(int);
extern void func_081290(int);
extern void func_081508(int, int, int);
extern void func_081528(int, int, int, int, int);
extern void func_0828E8(int, int, int);
extern void func_082A08(int, int);
extern void func_082D60(int);
extern void func_082F10(int);
extern void func_085CB8(int, int, int, int, int, int);
extern int func_01F208(int slot, int bank);
extern void func_0E9A68(Matrix *, float);
extern void func_0E9AF8(Matrix *, float);
extern void func_0EA288(Matrix *, Matrix *, Matrix *);
extern void func_070C20(void);
extern void func_081400(float, float);
extern void func_01DCC0(void *record, int id, int variant, int index);
extern void func_06CA30(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0B2FA0(void)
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

    if (D_00244578 == 0 || (D_00159698 == 0 && D_0015969C == 0))
        return;

    func_06D640(D_00244580, 0, 0, 0.033333335f);
    func_0702B8();
    func_06E708(D_00244578->mesh->animator);
    func_070308();
    func_081520(0);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 255);
    func_081528(0, 2, 3, 0, 0);
    if (D_001596CC) {
        func_0828E8(1, 0, 1);
        func_082A08(1, 1);
        func_082D60(1);
        func_082F10(1);
        func_085CB8(240, 0, 240, 272, 0xff0000, 0);
        func_082A08(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_001595E8[D_00159628][D_00159624];
    variant = func_01F208(id, -1);
    matrix = D_00244538;
    work.lift = D_0016C540;
    offset = D_0016C540;
    matrix = D_0016C540;
    D_001596D4 += D_001596D0;
    work.lift.m[12] = D_001596D8;
    work.lift.m[13] = D_00159390[D_00159628][D_00159624][variant].height;
    work.lift.m[14] = D_001596DC;
    offset.m[12] = D_00159390[D_00159628][D_00159624][variant].x;
    offset.m[13] = D_00159390[D_00159628][D_00159624][variant].y;
    offset.m[14] = D_001596C8;
    if (D_00159390[D_00159628][D_00159624][variant].upright) {
        func_0E9A68(&rotation, D_001596D4);
        func_0E9AF8(&quarter, 1.5707963705062866f);
        func_0EA288(&matrix, &matrix, &work.lift);
        func_0EA288(&matrix, &matrix, &quarter);
        func_0EA288(&matrix, &matrix, &rotation);
    } else {
        func_0E9A68(&rotation, D_001596D4);
        func_0EA288(&matrix, &matrix, &work.lift);
        func_0EA288(&matrix, &matrix, &rotation);
    }
    func_0EA288(&matrix, &matrix, &offset);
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

    if (D_001596E0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001596E1)
            Gum_Ortho(D_001596B0[0], D_001596B0[1], D_001596B0[2], D_001596B0[3], D_001596B0[4], D_001596B0[5]);
        Gum_StoreMatrix(&D_002444F8);
    }
    if (D_001596E2 && !D_001596E0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001596A0, D_001596A4, D_001596A8, D_001596AC);
    }
    func_070C20();

    {
        Texture *t = D_00244578->mesh->texture;
        float size = 1.0f;

        if (D_00159390[D_00159628][D_00159624][variant].size != 0.0f)
            size = D_00159390[D_00159628][D_00159624][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_00148C2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_081400(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_01DCC0(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_06CA30(D_00244578->mesh, D_00183860, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_085CB8(0, 0, 1, 1, 0xff0000, 0);
    if (D_001596E0 || D_001596E2) {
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
    func_081290(10);
}
