/* RAC5 role
 * Symbol: func_0BBC48
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_00161FC8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_0FD030 builds the rotation, func_02EDC8 places the six parts,
 *   and func_079768 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_00161FC8 and of the flag at +0x2E0 of
 *   D_00182FA8 is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BBC48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BBC48 */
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

extern int D_00161FC8;
extern u8 D_0016201C;
extern float D_00162020;
extern Vec3 D_00162008;
extern int D_00162028[];
extern u8 D_00162040;
extern u8 D_00162041;
extern u8 D_00162042;
extern float D_00161FE0[];
extern float D_00161FF8;
extern float D_00161FFC;
extern float D_00162000;
extern float D_00162004;
extern u32 D_001688F8[];
extern Player D_00186D40;
extern Menu *D_00182FA8;
extern int D_001913E0;
extern Matrix D_00281E00;
extern Matrix D_00281E40;
extern Body *D_00281E80;
extern Entry *D_00281E84;
extern char D_00281EC0[];
extern float D_00281CD0;
extern Display *D_0015332C;

extern void func_08F238(int);
extern void func_08F0F8(int, int);
extern void func_08F100(int, int);
extern void func_08F108(int, int);
extern void func_08EF88(int);
extern void func_08F220(int, int, int);
extern void func_08F240(int, int, int, int, int);
extern void func_090600(u8, u8, u32);
extern void func_090720(int, int);
extern void func_090A78(int);
extern void func_090C28(int);
extern void func_0939D0(int, int, int, int, int, int);
extern void func_0FD030(Matrix *, float);
extern void func_0FD6F8(Matrix *, Matrix *, Matrix *);
extern void func_07CFF0(void);
extern void func_07A378(void *, void *, void *, float);
extern void func_07A5B8(void *);
extern void func_02FAA8(Player *, Body *);
extern void func_07D040(void);
extern void func_02EDC8(Player *, Body *, Matrix *);
extern void func_031BD8(int);
extern void func_02FA68(Body *, Player *);
extern void func_07D970(void);
extern void func_08F118(float, float);
extern void func_079768(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0BBC48(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_00186D40;
    int texture;
    float length;

    if (D_00161FC8 == 1 || D_00281E84 == 0)
        return;

    func_08F238(0);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 255);
    func_08F240(0, 2, 3, 0, 0);
    if (D_0016201C) {
        func_090600(1, 0, 1);
        func_090720(1, 1);
        func_090A78(1);
        func_090C28(1);
        func_0939D0(240, 0, 240, 272, 0xff0000, 0);
        func_090720(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_00162020 += 0.025f;
    matrix = D_00281E40;
    func_0FD030(&work.rotation, angle);
    func_0FD6F8(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_00162008.x;
    matrix.m[14] = D_00162008.z;
    matrix.m[13] = D_00162008.y;
    Gum_LoadMatrix4(&matrix);

    func_07CFF0();
    func_07A378(D_00281EC0, 0, 0, 0.033333335f);
    func_07A5B8(D_00281EC0);
    func_02FAA8(player, player->body);
    func_07D040();
    func_02EDC8(player, player->body, &matrix);

    texture = D_001913E0;
    if (D_00182FA8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_031BD8(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_02FA68(player->parts[i], player);
                D_00162028[i] = D_001913E0;
            }
        }
    } else {
        D_00281E80->alpha = 0;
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

    if (D_00162040) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00162041)
            Gum_Ortho(D_00161FE0[0], D_00161FE0[1], D_00161FE0[2], D_00161FE0[3], D_00161FE0[4], D_00161FE0[5]);
        Gum_StoreMatrix(&D_00281E00);
    }
    if (D_00162042 && !D_00162040) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_00161FF8, D_00161FFC, D_00162000, D_00162004);
    }
    func_07D970();

    {
        Texture *t = D_00281E84->mesh->texture;
        float size = D_00281CD0;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0015332C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_08F118(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_079768(D_00281E84->mesh, texture, 0, D_00281E80->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_00182FA8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_001688F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_079768(player->parts[i]->model->entries[j].mesh, D_00162028[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0939D0(0, 0, 1, 1, 0xff0000, 0);
    if (D_00162040 || D_00162042) {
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
