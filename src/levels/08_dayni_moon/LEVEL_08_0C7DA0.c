/* RAC5 role
 * Symbol: func_0C7DA0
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
 * Evidence: D_002843D0 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_03EBE8 is called for each object and func_03DF48
 *   places six parts from bones. D_002550F8 maps the result of func_0002D8 to
 *   a model id, and func_0904B8 draws a model with a light. What func_091308
 *   and func_03EC28 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C7DA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C7DA0 */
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

extern Preview *D_00377DF4;
extern Object *D_00377DF0;
extern char D_00377E00[];
extern Matrix D_00377DB0;
extern Matrix D_00377D70;
extern Player D_002843D0;
extern Display *D_0023CB2C;
extern void *D_0028AA60;
extern void *D_002459F0[6];
extern int D_002550F8[];
extern int D_002459A4;
extern int D_002459A8;
extern Placement D_002459C0;
extern OrthoRange D_002459D0;
extern float D_002459AC;
extern float D_002459B0;
extern float D_002459B4;
extern float D_002459B8;
extern unsigned char D_002459E8;
extern float D_002459EC;
extern unsigned char D_00245A08;
extern unsigned char D_00245A09;
extern unsigned char D_00245A0A;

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
extern void func_0910C8(void *animator, int a, int b, float dt);
extern void func_093D40(void);
extern void func_091308(void *animator);
extern void func_03EC28(Player *player, int animation);
extern void func_03DF48(Player *player, int animation, Matrix *matrix);
extern void func_03EBE8(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_093D90(void);
extern void func_0AB4B8(int a);
extern void func_0AB378(int a, int b);
extern void func_0AB380(int a, int b);
extern void func_0AB388(int a, int b);
extern void func_0AB208(int a);
extern void func_0AB4A0(int a, int b, int c);
extern void func_0AB4C0(int a, int b, int c, int d, int e);
extern void func_0AC8E8(int a, int b, int c);
extern void func_0ACA08(int a, int b);
extern void func_0ACD60(int a);
extern void func_0ACF10(int a);
extern void func_0AFCB8(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_135110(Matrix *matrix, float angle);
extern void func_1363B8(Matrix *out, Matrix *a, Matrix *b);
extern void func_094880(void);
extern void func_0AB398(float a, float b);
extern void func_0904B8(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0C7DA0(float angle, float height)
{
    Player *player = &D_002843D0;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_00377DF4 == 0)
        return;
    if (D_002459A4 == 0 && D_002459A8 == 0)
        return;
    func_0AB4B8(0);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 0xFF);
    func_0AB4C0(0, 2, 3, 0, 0);
    if (D_002459E8) {
        func_0AC8E8(1, 0, 1);
        func_0ACA08(1, 1);
        func_0ACD60(1);
        func_0ACF10(1);
        func_0AFCB8(240, 0, 240, 272, 0xFF0000, 0);
        func_0ACA08(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_002459EC += 0.02500000037252903f;
    model = D_00377DB0;
    func_135110(&scratch.turn, angle);
    func_1363B8(&model, &model, &scratch.turn);
    model.position.x = D_002459C0.x;
    model.position.z = D_002459C0.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_002459C0.y;
    Gum_LoadMatrix(&model);
    func_093D40();
    func_0910C8(D_00377E00, 0, 0, 0.03333333507180214f);
    func_091308(D_00377E00);
    func_03EC28(player, player->animation);
    func_093D90();
    func_03DF48(player, player->animation, &model);
    light = D_0028AA60;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_03EBE8(player->attached[i], player);
            D_002459F0[i] = D_0028AA60;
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
    if (D_00245A08) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_00245A09)
            Gum_Ortho(D_002459D0.left, D_002459D0.right, D_002459D0.bottom, D_002459D0.top, D_002459D0.near, D_002459D0.far);
        Gum_StoreMatrix(&D_00377D70);
    }
    if (D_00245A0A && !D_00245A08) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_002459AC, D_002459B0, D_002459B4, D_002459B8);
    }
    func_094880();
    bounds = D_00377DF4->model->bounds;
    zoom = 1.0f;
    if (D_002459C0.scale != 0.0f)
        zoom = D_002459C0.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_0023CB2C->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0AB398(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_0904B8(D_00377DF4->model, light, 0.0f, 0, D_00377DF0->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_002550F8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_0904B8(player->attached[k]->table->entries[j].model, D_002459F0[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_0AFCB8(0, 0, 1, 1, 0xFF0000, 0);
    if (D_00245A08 || D_00245A0A)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
