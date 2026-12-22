/* RAC5 role
 * Symbol: func_0CF760
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_00216F48 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_127200 builds the rotation, func_0393A8 places the six parts,
 *   and func_08A420 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_00216F48 and of the flag at +0x2E0 of
 *   D_00246CA8 is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CF760; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CF760 */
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

extern int D_00216F48;
extern u8 D_00216F9C;
extern float D_00216FA0;
extern Vec3 D_00216F88;
extern int D_00216FA8[];
extern u8 D_00216FC0;
extern u8 D_00216FC1;
extern u8 D_00216FC2;
extern float D_00216F60[];
extern float D_00216F78;
extern float D_00216F7C;
extern float D_00216F80;
extern float D_00216F84;
extern u32 D_00220178[];
extern Player D_0024AA40;
extern Menu *D_00246CA8;
extern int D_002510E0;
extern Matrix D_00341B40;
extern Matrix D_00341B80;
extern Body *D_00341BC0;
extern Entry *D_00341BC4;
extern char D_00341C00[];
extern float D_00341A10;
extern Display *D_002082AC;

extern void func_0A2BC0(int);
extern void func_0A2A80(int, int);
extern void func_0A2A88(int, int);
extern void func_0A2A90(int, int);
extern void func_0A2910(int);
extern void func_0A2BA8(int, int, int);
extern void func_0A2BC8(int, int, int, int, int);
extern void func_0A3FF0(u8, u8, u32);
extern void func_0A4110(int, int);
extern void func_0A4468(int);
extern void func_0A4618(int);
extern void func_0A73C0(int, int, int, int, int, int);
extern void func_127200(Matrix *, float);
extern void func_128350(Matrix *, Matrix *, Matrix *);
extern void func_08DCA8(void);
extern void func_08B030(void *, void *, void *, float);
extern void func_08B270(void *);
extern void func_03A088(Player *, Body *);
extern void func_08DCF8(void);
extern void func_0393A8(Player *, Body *, Matrix *);
extern void func_03C5E8(int);
extern void func_03A048(Body *, Player *);
extern void func_08E7E8(void);
extern void func_0A2AA0(float, float);
extern void func_08A420(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0CF760(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_0024AA40;
    int texture;
    float length;

    if (D_00216F48 == 1 || D_00341BC4 == 0)
        return;

    func_0A2BC0(0);
    func_0A2A80(1, 1);
    func_0A2A88(0, 1);
    func_0A2A90(0, 0);
    func_0A2910(9);
    func_0A2910(4);
    func_0A2910(0);
    func_0A2BA8(6, 0, 255);
    func_0A2BC8(0, 2, 3, 0, 0);
    if (D_00216F9C) {
        func_0A3FF0(1, 0, 1);
        func_0A4110(1, 1);
        func_0A4468(1);
        func_0A4618(1);
        func_0A73C0(240, 0, 240, 272, 0xff0000, 0);
        func_0A4110(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_00216FA0 += 0.025f;
    matrix = D_00341B80;
    func_127200(&work.rotation, angle);
    func_128350(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_00216F88.x;
    matrix.m[14] = D_00216F88.z;
    matrix.m[13] = D_00216F88.y;
    Gum_LoadMatrix4(&matrix);

    func_08DCA8();
    func_08B030(D_00341C00, 0, 0, 0.033333335f);
    func_08B270(D_00341C00);
    func_03A088(player, player->body);
    func_08DCF8();
    func_0393A8(player, player->body, &matrix);

    texture = D_002510E0;
    if (D_00246CA8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_03C5E8(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_03A048(player->parts[i], player);
                D_00216FA8[i] = D_002510E0;
            }
        }
    } else {
        D_00341BC0->alpha = 0;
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

    if (D_00216FC0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00216FC1)
            Gum_Ortho(D_00216F60[0], D_00216F60[1], D_00216F60[2], D_00216F60[3], D_00216F60[4], D_00216F60[5]);
        Gum_StoreMatrix(&D_00341B40);
    }
    if (D_00216FC2 && !D_00216FC0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00216F78, D_00216F7C, D_00216F80, D_00216F84);
    }
    func_08E7E8();

    {
        Texture *t = D_00341BC4->mesh->texture;
        float size = D_00341A10;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_002082AC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0A2AA0(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_08A420(D_00341BC4->mesh, texture, 0, D_00341BC0->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_00246CA8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_00220178[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_08A420(player->parts[i]->model->entries[j].mesh, D_00216FA8[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0A73C0(0, 0, 1, 1, 0xff0000, 0);
    if (D_00216FC0 || D_00216FC2) {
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
