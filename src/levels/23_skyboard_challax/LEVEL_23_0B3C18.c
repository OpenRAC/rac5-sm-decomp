/* RAC5 role
 * Symbol: func_0B3C18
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
 * Evidence: D_002025C0 is the player record; its words at +0x5B8 are the six
 *   attached objects. func_033048 is called for each object and func_0323A8
 *   places six parts from bones. D_001DE5F8 maps the result of func_0002D8 to
 *   a model id, and func_07E210 draws a model with a light. What func_07F060
 *   and func_033088 do to the pose is not described here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B3C18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B3C18 */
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

extern Preview *D_002F9FB4;
extern Object *D_002F9FB0;
extern char D_002F9FC0[];
extern Matrix D_002F9F70;
extern Matrix D_002F9F30;
extern Player D_002025C0;
extern Display *D_001C73AC;
extern void *D_0020CC60;
extern void *D_001CFF30[6];
extern int D_001DE5F8[];
extern int D_001CFEE4;
extern int D_001CFEE8;
extern Placement D_001CFF00;
extern OrthoRange D_001CFF10;
extern float D_001CFEEC;
extern float D_001CFEF0;
extern float D_001CFEF4;
extern float D_001CFEF8;
extern unsigned char D_001CFF28;
extern float D_001CFF2C;
extern unsigned char D_001CFF48;
extern unsigned char D_001CFF49;
extern unsigned char D_001CFF4A;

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
extern void func_07EE20(void *animator, int a, int b, float dt);
extern void func_081A98(void);
extern void func_07F060(void *animator);
extern void func_033088(Player *player, int animation);
extern void func_0323A8(Player *player, int animation, Matrix *matrix);
extern void func_033048(Object *object, Player *player);
extern unsigned int func_0002D8(int index);
extern void func_081AE8(void);
extern void func_097900(int a);
extern void func_0977C0(int a, int b);
extern void func_0977C8(int a, int b);
extern void func_0977D0(int a, int b);
extern void func_097650(int a);
extern void func_0978E8(int a, int b, int c);
extern void func_097908(int a, int b, int c, int d, int e);
extern void func_098D30(int a, int b, int c);
extern void func_098E50(int a, int b);
extern void func_0991A8(int a);
extern void func_099358(int a);
extern void func_09C100(int x, int y, int width, int height, unsigned int color, unsigned int depth);
extern void func_114C88(Matrix *matrix, float angle);
extern void func_115DD8(Matrix *out, Matrix *a, Matrix *b);
extern void func_0825C0(void);
extern void func_0977E0(float a, float b);
extern void func_07E210(Model *model, void *light, float x, int a, int b, int c, int d, float y, float scale, int e, int f);


static __inline__ void PopMode(int mode)
{
    Gum_MatrixMode(mode);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

void func_0B3C18(float angle, float height)
{
    Player *player = &D_002025C0;
    Matrix model;
    Scratch scratch;
    Bounds *bounds;
    void *light;
    float zoom;
    float length;
    unsigned int i;
    unsigned int j;
    int k;

    if (D_002F9FB4 == 0)
        return;
    if (D_001CFEE4 == 0 && D_001CFEE8 == 0)
        return;
    func_097900(0);
    func_0977C0(1, 1);
    func_0977C8(0, 1);
    func_0977D0(0, 0);
    func_097650(9);
    func_097650(4);
    func_097650(0);
    func_0978E8(6, 0, 0xFF);
    func_097908(0, 2, 3, 0, 0);
    if (D_001CFF28) {
        func_098D30(1, 0, 1);
        func_098E50(1, 1);
        func_0991A8(1);
        func_099358(1);
        func_09C100(240, 0, 240, 272, 0xFF0000, 0);
        func_098E50(1, 2);
    }
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    D_001CFF2C += 0.02500000037252903f;
    model = D_002F9F70;
    func_114C88(&scratch.turn, angle);
    func_115DD8(&model, &model, &scratch.turn);
    model.position.x = D_001CFF00.x;
    model.position.z = D_001CFF00.z;
    if (height != 0.0f)
        model.position.y = height;
    else
        model.position.y = D_001CFF00.y;
    Gum_LoadMatrix(&model);
    func_081A98();
    func_07EE20(D_002F9FC0, 0, 0, 0.03333333507180214f);
    func_07F060(D_002F9FC0);
    func_033088(player, player->animation);
    func_081AE8();
    func_0323A8(player, player->animation, &model);
    light = D_0020CC60;
    for (i = 0; i < 6; i++) {
        if (player->attached[i]) {
            func_033048(player->attached[i], player);
            D_001CFF30[i] = D_0020CC60;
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
    if (D_001CFF48) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        if (D_001CFF49)
            Gum_Ortho(D_001CFF10.left, D_001CFF10.right, D_001CFF10.bottom, D_001CFF10.top, D_001CFF10.near, D_001CFF10.far);
        Gum_StoreMatrix(&D_002F9F30);
    }
    if (D_001CFF4A && !D_001CFF48) {
        Gum_MatrixMode(0);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_Perspective(D_001CFEEC, D_001CFEF0, D_001CFEF4, D_001CFEF8);
    }
    func_0825C0();
    bounds = D_002F9FB4->model->bounds;
    zoom = 1.0f;
    if (D_001CFF00.scale != 0.0f)
        zoom = D_001CFF00.scale;
    memset(&scratch.scale, 0, sizeof(Vec3));
    scratch.scale.x = zoom;
    scratch.scale.y = zoom;
    scratch.scale.z = zoom;
    if (D_001C73AC->widescreen)
        scratch.scale.x *= 1.3333332538604736f;
    Gum_Scale(&scratch.scale);
    func_0977E0(bounds->center, -bounds->height);
    length = sqrtf(model.forward.x * model.forward.x + model.forward.y * model.forward.y + model.forward.z * model.forward.z);
    func_07E210(D_002F9FB4->model, light, 0.0f, 0, D_002F9FB0->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
    Gum_MatrixMode(2);
    for (k = 0; k < 6; k++) {
        if (player->attached[k]) {
            int id = D_001DE5F8[func_0002D8(k)];

            for (j = 0; j < 8; j++) {
                if (player->attached[k]->table->entries[j].id == id) {
                    Gum_LoadObjectMatrix(&player->attached[k]->matrix);
                    length = sqrtf(player->attached[k]->matrix.forward.x * player->attached[k]->matrix.forward.x + player->attached[k]->matrix.forward.y * player->attached[k]->matrix.forward.y + player->attached[k]->matrix.forward.z * player->attached[k]->matrix.forward.z);
                    func_07E210(player->attached[k]->table->entries[j].model, D_001CFF30[k], 0.0f, 0, player->attached[k]->light_mask, 1, 0, 0.0f, 1.0f / length, 0, 0);
                    break;
                }
            }
        }
    }
    func_09C100(0, 0, 1, 1, 0xFF0000, 0);
    if (D_001CFF48 || D_001CFF4A)
        PopMode(0);
    PopMode(1);
    PopMode(2);
}
