/* RAC5 role
 * Symbol: func_0ADD48
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001578C8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_0E9A68 builds the rotation, func_02E1A0 places the six parts,
 *   and func_06CA30 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001578C8 and of the flag at +0x2E0 of
 *   D_00179528 is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0ADD48, LEVEL_21.REL + 0x0ADD48; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0ADD48 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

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
} Mesh;

typedef struct {
    char pad00[0x04];
    Mesh *mesh;
    char pad08[0x20 - 0x08];
    u32 id;
    char pad24[0x34 - 0x24];
} Entry;

typedef struct {
    char pad00[0x04];
    Entry *entries;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
    char pad44[0x74 - 0x44];
    u16 alpha;
} Body;

typedef struct {
    char pad000[0x10C];
    u16 alpha;
    char pad10E[0x59C - 0x10E];
    Body *body;
    char pad5A0[0x5B8 - 0x5A0];
    Body *parts[6];
    char pad5D0[0x960 - 0x5D0];
    u64 flags;
} Player;

typedef struct { char pad000[0x2E0]; char hidden; } Menu;
typedef struct { char pad00[0x20]; int wide; } Display;

extern int D_001578C8;
extern u8 D_0015791C;
extern float D_00157920;
extern Vec3 D_00157908;
extern int D_00157928[];
extern u8 D_00157940;
extern u8 D_00157941;
extern u8 D_00157942;
extern float D_001578E0[];
extern float D_001578F8;
extern float D_001578FC;
extern float D_00157900;
extern float D_00157904;
extern u32 D_0015FBF8[];
extern Player D_0017D2C0;
extern Menu *D_00179528;
extern int D_00183860;
extern Matrix D_00243A80;
extern Matrix D_00243AC0;
extern Body *D_00243B00;
extern Entry *D_00243B04;
extern char D_00243B40[];
extern float D_00243950;
extern Display *D_00148C2C;

extern void func_081520(int);
extern void func_0813E0(int, int);
extern void func_0813E8(int, int);
extern void func_0813F0(int, int);
extern void func_081270(int);
extern void func_081508(int, int, int);
extern void func_081528(int, int, int, int, int);
extern void func_0828E8(u8, u8, u32);
extern void func_082A08(int, int);
extern void func_082D60(int);
extern void func_082F10(int);
extern void func_085CB8(int, int, int, int, int, int);
extern void func_0E9A68(Matrix *, float);
extern void func_0EA288(Matrix *, Matrix *, Matrix *);
extern void func_0702B8(void);
extern void func_06D640(void *, void *, void *, float);
extern void func_06D880(void *);
extern void func_02E420(Player *, Body *);
extern void func_070308(void);
extern void func_02E1A0(Player *, Body *, Matrix *);
extern void func_02F8F0(int);
extern void func_02E3E0(Body *, Player *);
extern void func_070C20(void);
extern void func_081400(float, float);
extern void func_06CA30(Mesh *, int, int, int, int, int, float, float, float, int, int);
extern u32 func_0002D8(int);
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
    Matrix rotation;
    struct {
        Vec3 eye;
        int pad0C;
        Vec3 at;
        int pad1C;
        Vec3 up;
    } view;
    Vec3 scale;
} PreviewWork;

void func_0ADD48(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_0017D2C0;
    int texture;
    float length;

    if (D_001578C8 == 1 || D_00243B04 == 0)
        return;

    func_081520(0);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 255);
    func_081528(0, 2, 3, 0, 0);
    if (D_0015791C) {
        func_0828E8(1, 0, 1);
        func_082A08(1, 1);
        func_082D60(1);
        func_082F10(1);
        func_085CB8(240, 0, 240, 272, 0xff0000, 0);
        func_082A08(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_00157920 += 0.025f;
    matrix = D_00243AC0;
    func_0E9A68(&work.rotation, angle);
    func_0EA288(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_00157908.x;
    matrix.m[14] = D_00157908.z;
    matrix.m[13] = D_00157908.y;
    Gum_LoadMatrix4(&matrix);

    func_0702B8();
    func_06D640(D_00243B40, 0, 0, 0.033333335f);
    func_06D880(D_00243B40);
    func_02E420(player, player->body);
    func_070308();
    func_02E1A0(player, player->body, &matrix);

    texture = D_00183860;
    if (D_00179528->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_02F8F0(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_02E3E0(player->parts[i], player);
                D_00157928[i] = D_00183860;
            }
        }
    } else {
        D_00243B00->alpha = 0;
    }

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

    if (D_00157940) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00157941)
            Gum_Ortho(D_001578E0[0], D_001578E0[1], D_001578E0[2], D_001578E0[3], D_001578E0[4], D_001578E0[5]);
        Gum_StoreMatrix(&D_00243A80);
    }
    if (D_00157942 && !D_00157940) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001578F8, D_001578FC, D_00157900, D_00157904);
    }
    func_070C20();

    {
        Texture *t = D_00243B04->mesh->texture;
        float size = D_00243950;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_00148C2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_081400(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_06CA30(D_00243B04->mesh, texture, 0, D_00243B00->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_00179528->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_0015FBF8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_06CA30(player->parts[i]->model->entries[j].mesh, D_00157928[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_085CB8(0, 0, 1, 1, 0xff0000, 0);
    if (D_00157940 || D_00157942) {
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
}
