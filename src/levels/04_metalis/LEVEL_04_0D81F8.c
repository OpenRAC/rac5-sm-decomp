/* RAC5 role
 * Symbol: func_0D81F8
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
 *   Perspective and Scale show the camera setup, func_08C268 advances the
 *   model D_00347540, D_0021DBD0 holds the placement records by D_0021DE68,
 *   D_0021DE64 and the variant from func_024B20, and func_08B658 draws the
 *   mesh. The menu itself is not named.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D81F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D81F8 */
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

extern Entry *D_00347538;
extern int D_0021DED8;
extern int D_0021DEDC;
extern char D_00347540[];
extern u8 D_0021DF0C;
extern int D_0021DE28[][5];
extern int D_0021DE64;
extern int D_0021DE68;
extern Placement D_0021DBD0[][5][2];
extern Matrix D_003474F8;
extern Matrix D_00231740;
extern Matrix D_003474B8;
extern float D_0021DF10;
extern float D_0021DF14;
extern float D_0021DF18;
extern float D_0021DF1C;
extern float D_0021DF08;
extern u8 D_0021DF20;
extern u8 D_0021DF21;
extern u8 D_0021DF22;
extern float D_0021DEF0[];
extern float D_0021DEE0;
extern float D_0021DEE4;
extern float D_0021DEE8;
extern float D_0021DEEC;
extern Display *D_0020D12C;
extern int D_00255FE0;

extern void func_08C268(void *, int, int, float);
extern void func_08EEE0(void);
extern void func_08D330(int);
extern void func_08EF30(void);
extern void func_0A5DD0(int);
extern void func_0A5C90(int, int);
extern void func_0A5C98(int, int);
extern void func_0A5CA0(int, int);
extern void func_0A5B20(int);
extern void func_0A5B40(int);
extern void func_0A5DB8(int, int, int);
extern void func_0A5DD8(int, int, int, int, int);
extern void func_0A7200(int, int, int);
extern void func_0A7320(int, int);
extern void func_0A7678(int);
extern void func_0A7828(int);
extern void func_0AA5D0(int, int, int, int, int, int);
extern int func_024B20(int slot, int bank);
extern void func_12FCE8(Matrix *, float);
extern void func_12FD78(Matrix *, float);
extern void func_1310E8(Matrix *, Matrix *, Matrix *);
extern void func_08FA58(void);
extern void func_0A5CB0(float, float);
extern void func_0234B8(void *record, int id, int variant, int index);
extern void func_08B658(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D81F8(void)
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

    if (D_00347538 == 0 || (D_0021DED8 == 0 && D_0021DEDC == 0))
        return;

    func_08C268(D_00347540, 0, 0, 0.033333335f);
    func_08EEE0();
    func_08D330(D_00347538->mesh->animator);
    func_08EF30();
    func_0A5DD0(0);
    func_0A5C90(1, 1);
    func_0A5C98(0, 1);
    func_0A5CA0(0, 0);
    func_0A5B20(9);
    func_0A5B20(4);
    func_0A5B20(0);
    func_0A5DB8(6, 0, 255);
    func_0A5DD8(0, 2, 3, 0, 0);
    if (D_0021DF0C) {
        func_0A7200(1, 0, 1);
        func_0A7320(1, 1);
        func_0A7678(1);
        func_0A7828(1);
        func_0AA5D0(240, 0, 240, 272, 0xff0000, 0);
        func_0A7320(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    id = D_0021DE28[D_0021DE68][D_0021DE64];
    variant = func_024B20(id, -1);
    matrix = D_003474F8;
    work.lift = D_00231740;
    offset = D_00231740;
    matrix = D_00231740;
    D_0021DF14 += D_0021DF10;
    work.lift.m[12] = D_0021DF18;
    work.lift.m[13] = D_0021DBD0[D_0021DE68][D_0021DE64][variant].height;
    work.lift.m[14] = D_0021DF1C;
    offset.m[12] = D_0021DBD0[D_0021DE68][D_0021DE64][variant].x;
    offset.m[13] = D_0021DBD0[D_0021DE68][D_0021DE64][variant].y;
    offset.m[14] = D_0021DF08;
    if (D_0021DBD0[D_0021DE68][D_0021DE64][variant].upright) {
        func_12FCE8(&rotation, D_0021DF14);
        func_12FD78(&quarter, 1.5707963705062866f);
        func_1310E8(&matrix, &matrix, &work.lift);
        func_1310E8(&matrix, &matrix, &quarter);
        func_1310E8(&matrix, &matrix, &rotation);
    } else {
        func_12FCE8(&rotation, D_0021DF14);
        func_1310E8(&matrix, &matrix, &work.lift);
        func_1310E8(&matrix, &matrix, &rotation);
    }
    func_1310E8(&matrix, &matrix, &offset);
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

    if (D_0021DF20) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0021DF21)
            Gum_Ortho(D_0021DEF0[0], D_0021DEF0[1], D_0021DEF0[2], D_0021DEF0[3], D_0021DEF0[4], D_0021DEF0[5]);
        Gum_StoreMatrix(&D_003474B8);
    }
    if (D_0021DF22 && !D_0021DF20) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0021DEE0, D_0021DEE4, D_0021DEE8, D_0021DEEC);
    }
    func_08FA58();

    {
        Texture *t = D_00347538->mesh->texture;
        float size = 1.0f;

        if (D_0021DBD0[D_0021DE68][D_0021DE64][variant].size != 0.0f)
            size = D_0021DBD0[D_0021DE68][D_0021DE64][variant].size;
        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0020D12C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A5CB0(t->scale_u, -t->scale_v);
    }
    skipped = 0;
    func_0234B8(&skipped, id, -1, -1);
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_08B658(D_00347538->mesh, D_00255FE0, 0, skipped, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    func_0AA5D0(0, 0, 1, 1, 0xff0000, 0);
    if (D_0021DF20 || D_0021DF22) {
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
    func_0A5B40(10);
}
