/* RAC5 role
 * Symbol: func_0CBCA8
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001F1FC8 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_11FB48 builds the rotation, func_036B88 places the six parts,
 *   and func_085CA8 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001F1FC8 and of the flag at +0x2E0 of
 *   D_0021D0A8 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CBCA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CBCA8 */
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

extern int D_001F1FC8;
extern u8 D_001F201C;
extern float D_001F2020;
extern Vec3 D_001F2008;
extern int D_001F2028[];
extern u8 D_001F2040;
extern u8 D_001F2041;
extern u8 D_001F2042;
extern float D_001F1FE0[];
extern float D_001F1FF8;
extern float D_001F1FFC;
extern float D_001F2000;
extern float D_001F2004;
extern u32 D_001FA378[];
extern Player D_00220E40;
extern Menu *D_0021D0A8;
extern int D_002276A0;
extern Matrix D_00318100;
extern Matrix D_00318140;
extern Body *D_00318180;
extern Entry *D_00318184;
extern char D_003181C0[];
extern float D_00317FD0;
extern Display *D_001E332C;

extern void func_09F180(int);
extern void func_09F038(int, int);
extern void func_09F040(int, int);
extern void func_09F048(int, int);
extern void func_09EEC0(int);
extern void func_09F160(int, int, int);
extern void func_09F188(int, int, int, int, int);
extern void func_0A05B0(u8, u8, u32);
extern void func_0A06D0(int, int);
extern void func_0A0A28(int);
extern void func_0A0BD8(int);
extern void func_0A3980(int, int, int, int, int, int);
extern void func_11FB48(Matrix *, float);
extern void func_120DF0(Matrix *, Matrix *, Matrix *);
extern void func_089530(void);
extern void func_0868B8(void *, void *, void *, float);
extern void func_086AF8(void *);
extern void func_037868(Player *, Body *);
extern void func_089580(void);
extern void func_036B88(Player *, Body *, Matrix *);
extern void func_039C18(int);
extern void func_037828(Body *, Player *);
extern void func_08A058(void);
extern void func_09F058(float, float);
extern void func_085CA8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0CBCA8(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_00220E40;
    int texture;
    float length;

    if (D_001F1FC8 == 1 || D_00318184 == 0)
        return;

    func_09F180(0);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 255);
    func_09F188(0, 2, 3, 0, 0);
    if (D_001F201C) {
        func_0A05B0(1, 0, 1);
        func_0A06D0(1, 1);
        func_0A0A28(1);
        func_0A0BD8(1);
        func_0A3980(240, 0, 240, 272, 0xff0000, 0);
        func_0A06D0(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001F2020 += 0.025f;
    matrix = D_00318140;
    func_11FB48(&work.rotation, angle);
    func_120DF0(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_001F2008.x;
    matrix.m[14] = D_001F2008.z;
    matrix.m[13] = D_001F2008.y;
    Gum_LoadMatrix4(&matrix);

    func_089530();
    func_0868B8(D_003181C0, 0, 0, 0.033333335f);
    func_086AF8(D_003181C0);
    func_037868(player, player->body);
    func_089580();
    func_036B88(player, player->body, &matrix);

    texture = D_002276A0;
    if (D_0021D0A8->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_039C18(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_037828(player->parts[i], player);
                D_001F2028[i] = D_002276A0;
            }
        }
    } else {
        D_00318180->alpha = 0;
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

    if (D_001F2040) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001F2041)
            Gum_Ortho(D_001F1FE0[0], D_001F1FE0[1], D_001F1FE0[2], D_001F1FE0[3], D_001F1FE0[4], D_001F1FE0[5]);
        Gum_StoreMatrix(&D_00318100);
    }
    if (D_001F2042 && !D_001F2040) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001F1FF8, D_001F1FFC, D_001F2000, D_001F2004);
    }
    func_08A058();

    {
        Texture *t = D_00318184->mesh->texture;
        float size = D_00317FD0;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001E332C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_09F058(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_085CA8(D_00318184->mesh, texture, 0, D_00318180->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_0021D0A8->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_001FA378[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_085CA8(player->parts[i]->model->entries[j].mesh, D_001F2028[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0A3980(0, 0, 1, 1, 0xff0000, 0);
    if (D_001F2040 || D_001F2042) {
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
