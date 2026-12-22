/* RAC5 role
 * Symbol: func_0BFFD0
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0027ACA0 holds the loaded model and func_0BE010 the placement
 *   record of the page. D_001B35F4 grows by D_001B35F0 on each call and is
 *   passed to func_1035E8 as an angle, func_103678 gets a quarter turn, and
 *   func_104488 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001A2C34 and the meaning of func_020E28, which fills the mask given to
 *   func_079E10, are inferred.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BFFD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BFFD0 */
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

extern Model *D_0027ACA0;
extern int D_001B35E4;
extern int D_001B35E8;
extern unsigned char D_001B35EC;
extern unsigned char D_001B35ED;
extern float D_001B35F0;
extern struct {
    float value;
} D_001B35F4;
extern float D_001B35F8;
extern float D_001B35FC;
extern float D_001B3600;
extern Mat D_0027AC60;
extern Mat D_001CDE80;
extern unsigned char D_0027ACA8[];
extern Screen *D_001A2C34;
extern int D_001F1DE0;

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

extern Item *func_0BE010(void);
extern void func_07AA20(unsigned char *, int, int, float);
extern void func_07D6A0(void);
extern void func_07BAF0(int);
extern void func_07D6F0(void);
extern void func_08F718(int);
extern void func_08F568(unsigned);
extern void func_08F580(unsigned);
extern void func_08F480(int);
extern void func_08F5D8(int, int);
extern void func_08F5E0(int, int);
extern void func_08F5E8(int, int);
extern void func_08F5F0(void);
extern void func_08F460(int);
extern void func_08F700(int, int, int);
extern void func_08F720(int, int, int, int, int);
extern void func_090AE0(int, int, int);
extern void func_090C00(int, int);
extern void func_090F58(int);
extern void func_091108(int);
extern void func_093DC0(int, int, int, int, int, int);
extern void func_1035E8(Mat *, float);
extern void func_103678(Mat *, float);
extern void func_104488(Mat *, Mat *, Mat *);
extern void func_07E020(void);
extern void func_0774F0(Mat *, Mesh *, int, int, int, int, int);
extern void func_08F5F8(float, float);
extern void func_020E28(unsigned short *skipped, int id, int kind, int mode);
extern void func_079E10(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_097380(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0BFFD0(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0027ACA0 == 0)
        return;
    if (D_001B35E4 == 0 && D_001B35E8 == 0)
        return;
    item = func_0BE010();
    if (!D_001B35EC) {
        func_07AA20(D_0027ACA8, 0, 0, 0.033333335f);
        func_07D6A0();
        func_07BAF0(D_0027ACA0->mesh->skeleton);
        func_07D6F0();
    }
    func_08F718(0);
    func_08F568(0xFF7F7F7Fu);
    func_08F580(0xFFFFFFFFu);
    func_08F480(7);
    func_08F5D8(1, 1);
    func_08F5E0(0, 1);
    func_08F5E8(0, 0);
    ((void (*)(int, int, int, int))func_08F5F0)(0, 0, 1, 0);
    func_08F460(9);
    func_08F460(4);
    func_08F460(0);
    func_08F700(6, 0, 0xFF);
    func_08F720(0, 2, 3, 0, 0);
    if (D_001B35ED) {
        func_090AE0(1, 0, 1);
        func_090C00(1, 1);
        func_090F58(1);
        func_091108(1);
        func_093DC0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_090C00(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0027AC60;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001B35F4.value += D_001B35F0;
            center = D_001CDE80;
            move = D_001CDE80;
            model = D_001CDE80;
            center.m[12] = D_001B35F8;
            center.m[13] = item->center;
            center.m[14] = D_001B35FC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001B3600;
            if (item->upright) {
                func_1035E8(&spin, D_001B35F4.value);
                func_103678(&tilt, 1.5707964f);
                func_104488(&model, &model, &center);
                if (!D_001B35EC)
                    func_104488(&model, &model, &tilt);
                func_104488(&model, &model, &spin);
            } else {
                func_1035E8(&spin, D_001B35F4.value);
                func_104488(&model, &model, &center);
                func_104488(&model, &model, &spin);
            }
            func_104488(&model, &model, &move);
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
    func_07E020();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001A2C34->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001B35EC) {
        func_0774F0(&model, D_0027ACA0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_08F5F8(D_0027ACA0->mesh->texture->scale_u, -D_0027ACA0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_020E28(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_079E10(D_0027ACA0->mesh, D_001F1DE0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_093DC0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_097380();
}
