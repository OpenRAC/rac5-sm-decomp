/* RAC5 role
 * Symbol: func_0C4538
 * Name: DrawArmorPreview
 * Kind: inferred
 * Subsystem: Menu / Player preview
 * Confidence: medium
 * Behavior: Draws the player model of a menu page. It returns at once when
 *   D_001D6048 is 1 or no preview model is loaded. It sets the render state,
 *   turns the preview model by the angle argument, animates it, poses the six
 *   armor parts of the player, sets a camera four units from the origin with
 *   an optional orthographic or perspective projection, then draws the model
 *   and the matching mesh of each present part and restores the matrix stacks.
 * Evidence: The matrix stack imports LookAt, Ortho and Perspective set the
 *   camera, func_114C88 builds the rotation, func_0323A8 places the six parts,
 *   and func_07E210 receives a mesh, a texture value and the inverse length of
 *   a matrix row. The meaning of D_001D6048 and of the flag at +0x2E0 of
 *   D_001FE828 is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C4538; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C4538 */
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

extern int D_001D6048;
extern u8 D_001D609C;
extern float D_001D60A0;
extern Vec3 D_001D6088;
extern int D_001D60A8[];
extern u8 D_001D60C0;
extern u8 D_001D60C1;
extern u8 D_001D60C2;
extern float D_001D6060[];
extern float D_001D6078;
extern float D_001D607C;
extern float D_001D6080;
extern float D_001D6084;
extern u32 D_001DE5F8[];
extern Player D_002025C0;
extern Menu *D_001FE828;
extern int D_0020CC60;
extern Matrix D_002FD680;
extern Matrix D_002FD6C0;
extern Body *D_002FD700;
extern Entry *D_002FD704;
extern char D_002FD740[];
extern float D_002FD550;
extern Display *D_001C73AC;

extern void func_097900(int);
extern void func_0977C0(int, int);
extern void func_0977C8(int, int);
extern void func_0977D0(int, int);
extern void func_097650(int);
extern void func_0978E8(int, int, int);
extern void func_097908(int, int, int, int, int);
extern void func_098D30(u8, u8, u32);
extern void func_098E50(int, int);
extern void func_0991A8(int);
extern void func_099358(int);
extern void func_09C100(int, int, int, int, int, int);
extern void func_114C88(Matrix *, float);
extern void func_115DD8(Matrix *, Matrix *, Matrix *);
extern void func_081A98(void);
extern void func_07EE20(void *, void *, void *, float);
extern void func_07F060(void *);
extern void func_033088(Player *, Body *);
extern void func_081AE8(void);
extern void func_0323A8(Player *, Body *, Matrix *);
extern void func_0354B8(int);
extern void func_033048(Body *, Player *);
extern void func_0825C0(void);
extern void func_0977E0(float, float);
extern void func_07E210(Mesh *, int, int, int, int, int, float, float, float, int, int);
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

void func_0C4538(float angle)
{
    Matrix matrix;
    PreviewWork work;
    Player *player = &D_002025C0;
    int texture;
    float length;

    if (D_001D6048 == 1 || D_002FD704 == 0)
        return;

    func_097900(0);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 255);
    func_097908(0, 2, 3, 0, 0);
    if (D_001D609C) {
        func_098D30(1, 0, 1);
        func_098E50(1, 1);
        func_0991A8(1);
        func_099358(1);
        func_09C100(240, 0, 240, 272, 0xff0000, 0);
        func_098E50(1, 2);
    }

    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001D60A0 += 0.025f;
    matrix = D_002FD6C0;
    func_114C88(&work.rotation, angle);
    func_115DD8(&matrix, &matrix, &work.rotation);
    matrix.m[12] = D_001D6088.x;
    matrix.m[14] = D_001D6088.z;
    matrix.m[13] = D_001D6088.y;
    Gum_LoadMatrix4(&matrix);

    func_081A98();
    func_07EE20(D_002FD740, 0, 0, 0.033333335f);
    func_07F060(D_002FD740);
    func_033088(player, player->body);
    func_081AE8();
    func_0323A8(player, player->body, &matrix);

    texture = D_0020CC60;
    if (D_001FE828->hidden == 0) {
        u32 i;

        player->flags &= ~0x0004000000000000UL;
        player->body->alpha = player->alpha;
        func_0354B8(1);
        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                func_033048(player->parts[i], player);
                D_001D60A8[i] = D_0020CC60;
            }
        }
    } else {
        D_002FD700->alpha = 0;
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

    if (D_001D60C0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001D60C1)
            Gum_Ortho(D_001D6060[0], D_001D6060[1], D_001D6060[2], D_001D6060[3], D_001D6060[4], D_001D6060[5]);
        Gum_StoreMatrix(&D_002FD680);
    }
    if (D_001D60C2 && !D_001D60C0) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001D6078, D_001D607C, D_001D6080, D_001D6084);
    }
    func_0825C0();

    {
        Texture *t = D_002FD704->mesh->texture;
        float size = D_002FD550;

        memset(&work.scale, 0, sizeof(work.scale));
        work.scale.x = size;
        work.scale.y = size;
        work.scale.z = size;
        if (D_001C73AC->wide)
            work.scale.x = size * 1.3333333f;
        Gum_Scale(&work.scale);
        func_0977E0(t->scale_u, -t->scale_v);
    }
    length = sqrtf(matrix.m[8] * matrix.m[8] + matrix.m[9] * matrix.m[9] + matrix.m[10] * matrix.m[10]);
    func_07E210(D_002FD704->mesh, texture, 0, D_002FD700->alpha, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);

    if (D_001FE828->hidden == 0) {
        int i;

        for (i = 0; i < 6; i++) {
            if (player->parts[i] != 0) {
                u32 id = D_001DE5F8[func_0002D8(i)];
                u32 j;

                for (j = 0; j < 8; j++) {
                    if (player->parts[i]->model->entries[j].id == id) {
                        float len;

                        Gum_LoadMatrix(&player->parts[i]->matrix);
                        len = sqrtf(player->parts[i]->matrix.m[8] * player->parts[i]->matrix.m[8]
                                   + player->parts[i]->matrix.m[9] * player->parts[i]->matrix.m[9]
                                   + player->parts[i]->matrix.m[10] * player->parts[i]->matrix.m[10]);
                        func_07E210(player->parts[i]->model->entries[j].mesh, D_001D60A8[i], 0, 0, 1, 0, 0.0f, 0.0f, 1.0f / len, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    func_09C100(0, 0, 1, 1, 0xff0000, 0);
    if (D_001D60C0 || D_001D60C2) {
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
