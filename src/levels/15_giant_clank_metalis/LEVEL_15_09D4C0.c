/* RAC5 role
 * Symbol: func_09D4C0
 * Name: DrawPlayerPreview
 * Kind: descriptive
 * Subsystem: Menu / Model preview
 * Confidence: medium
 * Behavior: Draws the player model on a menu page, turned by the first
 *   parameter and, unless the second is 0, raised to that height. It poses the
 *   animation, refreshes the six attached objects and remembers the light of
 *   each. After setting the camera, the projection and a uniform scale it
 *   draws the main model, then for every attached object the entry of its
 *   model table whose id matches a value looked up for that place, with the
 *   light stored before. The matrices are restored at the end.
 * Evidence: D_0017D2C0 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_02E3E0 is called for each object and func_02E1A0
 *   places six parts from bones. D_0015FBF8 maps the result of func_0002D8 to
 *   a model id, and func_06CA30 draws a model with a light. What func_06D880
 *   and func_02E420 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09D4C0, LEVEL_21.REL + 0x09D4C0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09D4C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[8];
    float center;
    float height;
} Bounds;

typedef struct {
    char pad00[0x1C];
    Bounds *bounds;
} Model;

typedef struct {
    int pad00;
    Model *model;
} Preview;

typedef struct {
    int pad00;
    Model *model;
    char pad08[0x18];
    int id;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    int pad00;
    ModelEntry *entries;
} ModelTable;

typedef struct {
    Matrix matrix;
    ModelTable *table;
    char pad44[0x74 - 0x44];
    unsigned short light_mask;
} Object;

typedef struct {
    char pad00[0x59C];
    int animation;
    char pad5A0[0x5B8 - 0x5A0];
    Object *attached[6];
} Player;

typedef struct {
    char pad00[0x20];
    int widescreen;
} Display;

typedef struct {
    float x, y, z, scale;
} Placement;

typedef struct {
    float left, right, bottom, top, near, far;
} OrthoRange;

typedef union {
    Matrix turn;
    struct {
        Vec4 eye;
        Vec4 target;
        Vec4 up;
    } view;
    Vec3 scale;
} Scratch;

extern Preview *D_002403B4;
extern Object *D_002403B0;
extern char D_002403C0[];
extern Matrix D_00240370;
extern Matrix D_00240330;
extern Player D_0017D2C0;
extern Display *D_00148C2C;
extern void *D_00183860;
extern void *D_001517B0[6];
extern int D_0015FBF8[];
extern int D_00151764;
extern int D_00151768;
extern Placement D_00151780;
extern OrthoRange D_00151790;
extern float D_0015176C;
extern float D_00151770;
extern float D_00151774;
extern float D_00151778;
extern unsigned char D_001517A8;
extern float D_001517AC;
extern unsigned char D_001517C8;
extern unsigned char D_001517C9;
extern unsigned char D_001517CA;

extern float sqrtf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadObjectMatrix(Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(Vec4 *eye, Vec4 *target, Vec4 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Ortho(float left, float right, float bottom, float top, float near, float far) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void Gum_Perspective(float fovy, float aspect, float near, float far) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void func_06D640(void *animator, int a, int b, float dt);
extern void func_0702B8(void);
extern void func_06D880(void *animator);
extern void func_02E420(Player *player, int animation);
extern void func_02E1A0(Player *player, int animation, Matrix *matrix);
extern void func_02E3E0(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_070308(void);
extern void func_081520(int a);
extern void func_0813E0(int a, int b);
extern void func_0813E8(int a, int b);
extern void func_0813F0(int a, int b);
extern void func_081270(int a);
extern void func_081508(int a, int b, int c);
extern void func_081528(int a, int b, int c, int d, int e);
extern void func_0828E8(int a, int b, int c);
extern void func_082A08(int a, int b);
extern void func_082D60(int a);
extern void func_082F10(int a);
extern void func_085CB8(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0E9A68(Matrix *matrix, float angle);
extern void func_0EA288(Matrix *out, Matrix *a, Matrix *b);
extern void func_070C20(void);
extern void func_081400(float a, float b);
extern void func_06CA30(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_09D4C0(float angle, float height)
{
    Player *player = &D_0017D2C0;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_002403B4 == 0)
        return;
    if (D_00151764 == 0 && D_00151768 == 0)
        return;
    func_081520(0);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    func_081270(9);
    func_081270(4);
    func_081270(0);
    func_081508(6, 0, 0xFF);
    func_081528(0, 2, 3, 0, 0);
    if (D_001517A8) {
        func_0828E8(1, 0, 1);
        func_082A08(1, 1);
        func_082D60(1);
        func_082F10(1);
        func_085CB8(240, 0, 240, 272, 0xFF0000, 0);
        func_082A08(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001517AC += 0.02500000037252903f;
    model = D_00240370;
    func_0E9A68(&scratch.turn, angle);
    func_0EA288(&model, &model, &scratch.turn);
    model.position.x = D_00151780.x;
    model.position.z = D_00151780.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_00151780.y;
    Gum_LoadMatrix(&model);
    func_0702B8();
    func_06D640(D_002403C0, 0, 0, 0.03333333507180214f);
    func_06D880(D_002403C0);
    func_02E420(player, player->animation);
    func_070308();
    func_02E1A0(player, player->animation, &model);
    light = D_00183860;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_02E3E0(player->attached[i], player);
            D_001517B0[i] = D_00183860;
        }
    }
    Gum_MatrixMode(1);
    Gum_PushMatrix();
    Gum_LoadIdentity();
    scratch.view.eye.x = 0.0f;
    scratch.view.eye.y = 0.0f;
    scratch.view.eye.z = 4.0f;
    scratch.view.target.x = 0.0f;
    scratch.view.target.y = 0.0f;
    scratch.view.target.z = 0.0f;
    scratch.view.up.x = 0.0f;
    scratch.view.up.y = 1.0f;
    scratch.view.up.z = 0.0f;
    Gum_LookAt(&scratch.view.eye, &scratch.view.target, &scratch.view.up);
    if (D_001517C8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001517C9)
            Gum_Ortho(D_00151790.left, D_00151790.right, D_00151790.bottom, D_00151790.top, D_00151790.near, D_00151790.far);
        Gum_StoreMatrix(&D_00240330);
    }
    if (D_001517CA && !D_001517C8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0015176C, D_00151770, D_00151774, D_00151778);
    }
    func_070C20();
    bounds = D_002403B4->model->bounds;
    zoom = 1.0f;
    if (D_00151780.scale != 0.0f)
        zoom = D_00151780.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_00148C2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_081400(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_06CA30(D_002403B4->model, light, 0.0f, 0, D_002403B0->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_0015FBF8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_06CA30(player->attached[k]->table->entries[j].model, D_001517B0[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_085CB8(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001517C8 || D_001517CA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
