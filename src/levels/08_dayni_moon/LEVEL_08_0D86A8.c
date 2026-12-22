/* RAC5 role
 * Symbol: func_0D86A8
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_0024BB08 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_135110 builds the rotation, func_03DF48 places the six parts,
 *   and func_0904B8 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_0024BB08 and of the flag at +0x2E0 of
 *   D_00280628 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D86A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D86A8 */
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

extern int D_0024BB08;
extern u8 D_0024BB5C;
extern float D_0024BB60;
extern Vec3 D_0024BB48;
extern int D_0024BB68[];
extern u8 D_0024BB80;
extern u8 D_0024BB81;
extern u8 D_0024BB82;
extern float D_0024BB20[];
extern float D_0024BB38;
extern float D_0024BB3C;
extern float D_0024BB40;
extern float D_0024BB44;
extern u32 D_002550F8[];
extern Player D_002843D0;
extern Menu *D_00280628;
extern int D_0028AA60;
extern Matrix D_0037B4C0;
extern Matrix D_0037B500;
extern Body *D_0037B540;
extern Entry *D_0037B544;
extern char D_0037B580[];
extern float D_0037B390;
extern Display *D_0023CB2C;

extern void func_0AB4B8(int);
extern void func_0AB378(int, int);
extern void func_0AB380(int, int);
extern void func_0AB388(int, int);
extern void func_0AB208(int);
extern void func_0AB4A0(int, int, int);
extern void func_0AB4C0(int, int, int, int, int);
extern void func_0AC8E8(u8, u8, u32);
extern void func_0ACA08(int, int);
extern void func_0ACD60(int);
extern void func_0ACF10(int);
extern void func_0AFCB8(int, int, int, int, int, int);
extern void func_135110(Matrix *, float);
extern void func_1363B8(Matrix *, Matrix *, Matrix *);
extern void func_093D40(void);
extern void func_0910C8(void *, void *, void *, float);
extern void func_091308(void *);
extern void func_03EC28(Player *, Body *);
extern void func_093D90(void);
extern void func_03DF48(Player *, Body *, Matrix *);
extern void func_041120(int);
extern void func_03EBE8(Body *, Player *);
extern void func_094880(void);
extern void func_0AB398(float, float);
extern void func_0904B8(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0D86A8(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_002843D0;
    int texture;
    float length;

    if (D_0024BB08 == 1 || D_0037B544 == 0)
        return;

    func_0AB4B8(0);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 255);
    func_0AB4C0(0, 2, 3, 0, 0);
    if (D_0024BB5C) {
        func_0AC8E8(1, 0, 1);
        func_0ACA08(1, 1);
        func_0ACD60(1);
        func_0ACF10(1);
        func_0AFCB8(240, 0, 240, 272, 0xff0000, 0);
        func_0ACA08(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_0024BB60 += 0.025f;
    matrix = D_0037B500;
    func_135110(&work.rotation, angle);
    func_1363B8(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_0024BB48.x;
    matrix.m[14] = D_0024BB48.z;
    matrix.m[13] = D_0024BB48.y;
    Gum_LoadMatrix4(&matrix);

    func_093D40();
    func_0910C8(D_0037B580, 0, 0, 0.033333335f);
    func_091308(D_0037B580);
    func_03EC28(player, player->body);
    func_093D90();
    func_03DF48(player, player->body, &matrix);

    texture = D_0028AA60;
    if (D_00280628->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_041120(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_03EBE8(player->parts[i], player);
                D_0024BB68[i] = D_0028AA60;
            }
        }
    } else {
        D_0037B540->alpha = 0;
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

    if (D_0024BB80) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0024BB81)
            Gum_Ortho(D_0024BB20[0], D_0024BB20[1], D_0024BB20[2], D_0024BB20[3], D_0024BB20[4], D_0024BB20[5]);
        Gum_StoreMatrix(&D_0037B4C0);
    }
    if (D_0024BB82 && !D_0024BB80) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0024BB38, D_0024BB3C, D_0024BB40, D_0024BB44);
    }
    func_094880();

    {
        Texture *t = D_0037B544->mesh->texture;
        float size = D_0037B390;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_0023CB2C->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0AB398(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_0904B8(D_0037B544->mesh, texture, 0, D_0037B540->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_00280628->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_002550F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_0904B8(player->parts[i]->model->entries[j].mesh, D_0024BB68[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_0AFCB8(0, 0, 1, 1, 0xff0000, 0);
    if (D_0024BB80 || D_0024BB82) {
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
