/* RAC5 role
 * Symbol: func_0BF6D0
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0027AEA0 holds the loaded model and func_0BD710 the placement
 *   record of the page. D_001B38F4 grows by D_001B38F0 on each call and is
 *   passed to func_101F78 as an angle, func_102008 gets a quarter turn, and
 *   func_102640 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001A2F34 and the meaning of func_020830, which fills the mask given to
 *   func_0792A8, are inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BF6D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BF6D0 */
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

extern Model *D_0027AEA0;
extern int D_001B38E4;
extern int D_001B38E8;
extern unsigned char D_001B38EC;
extern unsigned char D_001B38ED;
extern float D_001B38F0;
extern struct {
    float value;
} D_001B38F4;
extern float D_001B38F8;
extern float D_001B38FC;
extern float D_001B3900;
extern Mat D_0027AE60;
extern Mat D_001CE200;
extern unsigned char D_0027AEA8[];
extern Screen *D_001A2F34;
extern int D_001F1FE0;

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

extern Item *func_0BD710(void);
extern void func_079EB8(unsigned char *, int, int, float);
extern void func_07CB38(void);
extern void func_07AF88(int);
extern void func_07CB88(void);
extern void func_08EE98(int);
extern void func_08ECE8(unsigned);
extern void func_08ED00(unsigned);
extern void func_08EC00(int);
extern void func_08ED58(int, int);
extern void func_08ED60(int, int);
extern void func_08ED68(int, int);
extern void func_08ED70(void);
extern void func_08EBE0(int);
extern void func_08EE80(int, int, int);
extern void func_08EEA0(int, int, int, int, int);
extern void func_090260(int, int, int);
extern void func_090380(int, int);
extern void func_0906D8(int);
extern void func_090888(int);
extern void func_093540(int, int, int, int, int, int);
extern void func_101F78(Mat *, float);
extern void func_102008(Mat *, float);
extern void func_102640(Mat *, Mat *, Mat *);
extern void func_07D4B8(void);
extern void func_076988(Mat *, Mesh *, int, int, int, int, int);
extern void func_08ED78(float, float);
extern void func_020830(unsigned short *skipped, int id, int kind, int mode);
extern void func_0792A8(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_096B00(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0BF6D0(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0027AEA0 == 0)
        return;
    if (D_001B38E4 == 0 && D_001B38E8 == 0)
        return;
    item = func_0BD710();
    if (!D_001B38EC) {
        func_079EB8(D_0027AEA8, 0, 0, 0.033333335f);
        func_07CB38();
        func_07AF88(D_0027AEA0->mesh->skeleton);
        func_07CB88();
    }
    func_08EE98(0);
    func_08ECE8(0xFF7F7F7Fu);
    func_08ED00(0xFFFFFFFFu);
    func_08EC00(7);
    func_08ED58(1, 1);
    func_08ED60(0, 1);
    func_08ED68(0, 0);
    ((void (*)(int, int, int, int))func_08ED70)(0, 0, 1, 0);
    func_08EBE0(9);
    func_08EBE0(4);
    func_08EBE0(0);
    func_08EE80(6, 0, 0xFF);
    func_08EEA0(0, 2, 3, 0, 0);
    if (D_001B38ED) {
        func_090260(1, 0, 1);
        func_090380(1, 1);
        func_0906D8(1);
        func_090888(1);
        func_093540(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_090380(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0027AE60;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001B38F4.value += D_001B38F0;
            center = D_001CE200;
            move = D_001CE200;
            model = D_001CE200;
            center.m[12] = D_001B38F8;
            center.m[13] = item->center;
            center.m[14] = D_001B38FC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001B3900;
            if (item->upright) {
                func_101F78(&spin, D_001B38F4.value);
                func_102008(&tilt, 1.5707964f);
                func_102640(&model, &model, &center);
                if (!D_001B38EC)
                    func_102640(&model, &model, &tilt);
                func_102640(&model, &model, &spin);
            } else {
                func_101F78(&spin, D_001B38F4.value);
                func_102640(&model, &model, &center);
                func_102640(&model, &model, &spin);
            }
            func_102640(&model, &model, &move);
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
    func_07D4B8();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001A2F34->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001B38EC) {
        func_076988(&model, D_0027AEA0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_08ED78(D_0027AEA0->mesh->texture->scale_u, -D_0027AEA0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_020830(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_0792A8(D_0027AEA0->mesh, D_001F1FE0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_093540(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_096B00();
}
