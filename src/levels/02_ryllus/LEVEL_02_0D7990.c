/* RAC5 role
 * Symbol: func_0D7990
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00343FA0 holds the loaded model and func_0D59C8 the placement
 *   record of the page. D_00219584 grows by D_00219580 on each call and is
 *   passed to func_12A118 as an angle, func_12A1A8 gets a quarter turn, and
 *   func_12B268 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_00208C2C and the meaning of func_024198, which fills the mask given to
 *   func_08EC80, are inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D7990; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D7990 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    unsigned char pad00[8];
    float scale_u;
    float scale_v;
} Texture;

typedef struct {
    unsigned char pad00[0x1C];
    Texture *texture;
    int skeleton;
} Mesh;

typedef struct {
    unsigned char pad00[4];
    Mesh *mesh;
} Model;

typedef struct {
    int parts;
    float x;
    float y;
    float scale;
    float center;
    unsigned char upright;
} Item;

typedef struct {
    unsigned char pad00[0x20];
    int wide;
} Screen;

extern Model *D_00343FA0;
extern int D_00219574;
extern int D_00219578;
extern unsigned char D_0021957C;
extern unsigned char D_0021957D;
extern float D_00219580;
extern struct {
    float value;
} D_00219584;
extern float D_00219588;
extern float D_0021958C;
extern float D_00219590;
extern Mat D_00343F60;
extern Mat D_0022CD40;
extern unsigned char D_00343FA8[];
extern Screen *D_00208C2C;
extern int D_00252CE0;

extern void MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void LoadMatrix(Mat *) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void LookAt(Vec3 *, Vec3 *, Vec3 *) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Scale(Vec3 *) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern float sqrtf(float);
extern void *memset(void *, int, int);

extern Item *func_0D59C8(void);
extern void func_08F890(unsigned char *, int, int, float);
extern void func_092508(void);
extern void func_090958(int);
extern void func_092558(void);
extern void func_0A74D0(int);
extern void func_0A7320(unsigned);
extern void func_0A7338(unsigned);
extern void func_0A7240(int);
extern void func_0A7390(int, int);
extern void func_0A7398(int, int);
extern void func_0A73A0(int, int);
extern void func_0A73A8(void);
extern void func_0A7220(int);
extern void func_0A74B8(int, int, int);
extern void func_0A74D8(int, int, int, int, int);
extern void func_0A8900(int, int, int);
extern void func_0A8A20(int, int);
extern void func_0A8D78(int);
extern void func_0A8F28(int);
extern void func_0ABCD0(int, int, int, int, int, int);
extern void func_12A118(Mat *, float);
extern void func_12A1A8(Mat *, float);
extern void func_12B268(Mat *, Mat *, Mat *);
extern void func_093030(void);
extern void func_08C420(Mat *, Mesh *, int, int, int, int, int);
extern void func_0A73B0(float, float);
extern void func_024198(unsigned short *skipped, int id, int kind, int mode);
extern void func_08EC80(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0AFD10(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0D7990(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00343FA0 == 0)
        return;
    if (D_00219574 == 0 && D_00219578 == 0)
        return;
    item = func_0D59C8();
    if (!D_0021957C) {
        func_08F890(D_00343FA8, 0, 0, 0.033333335f);
        func_092508();
        func_090958(D_00343FA0->mesh->skeleton);
        func_092558();
    }
    func_0A74D0(0);
    func_0A7320(0xFF7F7F7Fu);
    func_0A7338(0xFFFFFFFFu);
    func_0A7240(7);
    func_0A7390(1, 1);
    func_0A7398(0, 1);
    func_0A73A0(0, 0);
    ((void (*)(int, int, int, int))func_0A73A8)(0, 0, 1, 0);
    func_0A7220(9);
    func_0A7220(4);
    func_0A7220(0);
    func_0A74B8(6, 0, 0xFF);
    func_0A74D8(0, 2, 3, 0, 0);
    if (D_0021957D) {
        func_0A8900(1, 0, 1);
        func_0A8A20(1, 1);
        func_0A8D78(1);
        func_0A8F28(1);
        func_0ABCD0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A8A20(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_00343F60;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_00219584.value += D_00219580;
            center = D_0022CD40;
            move = D_0022CD40;
            model = D_0022CD40;
            center.m[12] = D_00219588;
            center.m[13] = item->center;
            center.m[14] = D_0021958C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_00219590;
            if (item->upright) {
                func_12A118(&spin, D_00219584.value);
                func_12A1A8(&tilt, 1.5707964f);
                func_12B268(&model, &model, &center);
                if (!D_0021957C)
                    func_12B268(&model, &model, &tilt);
                func_12B268(&model, &model, &spin);
            } else {
                func_12A118(&spin, D_00219584.value);
                func_12B268(&model, &model, &center);
                func_12B268(&model, &model, &spin);
            }
            func_12B268(&model, &model, &move);
        }
    }
    LoadMatrix(&model);
    MatrixMode(1);
    PushMatrix();
    LoadIdentity();
    {
        {
            Vec3 eye;
            Vec3 target;
            Vec3 up;

            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 4.0f;
            target.x = 0.0f;
            target.y = 0.0f;
            target.z = 0.0f;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            LookAt(&eye, &target, &up);
        }
    }
    func_093030();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_00208C2C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0021957C) {
        func_08C420(&model, D_00343FA0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0A73B0(D_00343FA0->mesh->texture->scale_u, -D_00343FA0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_024198(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_08EC80(D_00343FA0->mesh, D_00252CE0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0ABCD0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0AFD10();
}
