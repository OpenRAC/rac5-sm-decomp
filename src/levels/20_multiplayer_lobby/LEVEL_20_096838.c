/* RAC5 role
 * Symbol: func_096838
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
 * Evidence: D_0013BA10 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_030270 is called for each object and func_02F5E8
 *   places six parts from bones. D_00121478 maps the result of func_0002D8 to
 *   a model id, and func_067598 draws a model with a light. What func_0683E8
 *   and func_0302B0 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x096838; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x096838 */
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

extern Preview *D_0019A2F4;
extern Object *D_0019A2F0;
extern char D_0019A300[];
extern Matrix D_0019A2B0;
extern Matrix D_0019A270;
extern Player D_0013BA10;
extern Display *D_00104194;
extern void *D_001454E0;
extern void *D_0010D290[6];
extern int D_00121478[];
extern int D_0010D244;
extern int D_0010D248;
extern Placement D_0010D260;
extern OrthoRange D_0010D270;
extern float D_0010D24C;
extern float D_0010D250;
extern float D_0010D254;
extern float D_0010D258;
extern unsigned char D_0010D288;
extern float D_0010D28C;
extern unsigned char D_0010D2A8;
extern unsigned char D_0010D2A9;
extern unsigned char D_0010D2AA;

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
extern void func_0681A8(void *animator, int a, int b, float dt);
extern void func_06AE28(void);
extern void func_0683E8(void *animator);
extern void func_0302B0(Player *player, int animation);
extern void func_02F5E8(Player *player, int animation, Matrix *matrix);
extern void func_030270(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_06AE78(void);
extern void func_07A580(int a);
extern void func_07A440(int a, int b);
extern void func_07A448(int a, int b);
extern void func_07A450(int a, int b);
extern void func_07A2C8(int a);
extern void func_07A568(int a, int b, int c);
extern void func_07A588(int a, int b, int c, int d, int e);
extern void func_07B948(int a, int b, int c);
extern void func_07BA68(int a, int b);
extern void func_07BDC0(int a);
extern void func_07BF70(int a);
extern void func_07EC28(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_0DBD40(Matrix *matrix, float angle);
extern void func_0DC2B0(Matrix *out, Matrix *a, Matrix *b);
extern void func_06B7A8(void);
extern void func_07A460(float a, float b);
extern void func_067598(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_096838(float angle, float height)
{
    Player *player = &D_0013BA10;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_0019A2F4 == 0)
        return;
    if (D_0010D244 == 0 && D_0010D248 == 0)
        return;
    func_07A580(0);
    func_07A440(1, 1);
    func_07A448(0, 1);
    func_07A450(0, 0);
    func_07A2C8(9);
    func_07A2C8(4);
    func_07A2C8(0);
    func_07A568(6, 0, 0xFF);
    func_07A588(0, 2, 3, 0, 0);
    if (D_0010D288) {
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(240, 0, 240, 272, 0xFF0000, 0);
        func_07BA68(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_0010D28C += 0.02500000037252903f;
    model = D_0019A2B0;
    func_0DBD40(&scratch.turn, angle);
    func_0DC2B0(&model, &model, &scratch.turn);
    model.position.x = D_0010D260.x;
    model.position.z = D_0010D260.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_0010D260.y;
    Gum_LoadMatrix(&model);
    func_06AE28();
    func_0681A8(D_0019A300, 0, 0, 0.03333333507180214f);
    func_0683E8(D_0019A300);
    func_0302B0(player, player->animation);
    func_06AE78();
    func_02F5E8(player, player->animation, &model);
    light = D_001454E0;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_030270(player->attached[i], player);
            D_0010D290[i] = D_001454E0;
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
    if (D_0010D2A8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_0010D2A9)
            Gum_Ortho(D_0010D270.left, D_0010D270.right, D_0010D270.bottom, D_0010D270.top, D_0010D270.near, D_0010D270.far);
        Gum_StoreMatrix(&D_0019A270);
    }
    if (D_0010D2AA && !D_0010D2A8) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_0010D24C, D_0010D250, D_0010D254, D_0010D258);
    }
    func_06B7A8();
    bounds = D_0019A2F4->model->bounds;
    zoom = 1.0f;
    if (D_0010D260.scale != 0.0f)
        zoom = D_0010D260.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_00104194->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_07A460(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_067598(D_0019A2F4->model, light, 0.0f, 0, D_0019A2F0->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_00121478[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_067598(player->attached[k]->table->entries[j].model, D_0010D290[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_07EC28(0, 0, 1, 1, 0xFF0000, 0);
    if (D_0010D2A8 || D_0010D2AA)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
