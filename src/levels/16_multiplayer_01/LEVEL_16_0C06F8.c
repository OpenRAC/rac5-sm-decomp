/* RAC5 role
 * Symbol: func_0C06F8
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0027AB20 holds the loaded model and func_0BE738 the placement
 *   record of the page. D_001B2474 grows by D_001B2470 on each call and is
 *   passed to func_1036B0 as an angle, func_103740 gets a quarter turn, and
 *   func_103D78 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001A1AB4 and the meaning of func_0211E8, which fills the mask given to
 *   func_079928, are inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C06F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C06F8 */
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

extern Model *D_0027AB20;
extern int D_001B2464;
extern int D_001B2468;
extern unsigned char D_001B246C;
extern unsigned char D_001B246D;
extern float D_001B2470;
extern struct {
    float value;
} D_001B2474;
extern float D_001B2478;
extern float D_001B247C;
extern float D_001B2480;
extern Mat D_0027AAE0;
extern Mat D_001CCC80;
extern unsigned char D_0027AB28[];
extern Screen *D_001A1AB4;
extern int D_001F1C60;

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

extern Item *func_0BE738(void);
extern void func_07A538(unsigned char *, int, int, float);
extern void func_07D1B8(void);
extern void func_07B608(int);
extern void func_07D208(void);
extern void func_08FE88(int);
extern void func_08FCD0(unsigned);
extern void func_08FCE8(unsigned);
extern void func_08FBE8(int);
extern void func_08FD48(int, int);
extern void func_08FD50(int, int);
extern void func_08FD58(int, int);
extern void func_08FD60(void);
extern void func_08FBC8(int);
extern void func_08FE70(int, int, int);
extern void func_08FE90(int, int, int, int, int);
extern void func_091250(int, int, int);
extern void func_091370(int, int);
extern void func_0916C8(int);
extern void func_091878(int);
extern void func_094530(int, int, int, int, int, int);
extern void func_1036B0(Mat *, float);
extern void func_103740(Mat *, float);
extern void func_103D78(Mat *, Mat *, Mat *);
extern void func_07DB70(void);
extern void func_077008(Mat *, Mesh *, int, int, int, int, int);
extern void func_08FD68(float, float);
extern void func_0211E8(unsigned short *skipped, int id, int kind, int mode);
extern void func_079928(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_097AF0(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0C06F8(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0027AB20 == 0)
        return;
    if (D_001B2464 == 0 && D_001B2468 == 0)
        return;
    item = func_0BE738();
    if (!D_001B246C) {
        func_07A538(D_0027AB28, 0, 0, 0.033333335f);
        func_07D1B8();
        func_07B608(D_0027AB20->mesh->skeleton);
        func_07D208();
    }
    func_08FE88(0);
    func_08FCD0(0xFF7F7F7Fu);
    func_08FCE8(0xFFFFFFFFu);
    func_08FBE8(7);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    ((void (*)(int, int, int, int))func_08FD60)(0, 0, 1, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 0xFF);
    func_08FE90(0, 2, 3, 0, 0);
    if (D_001B246D) {
        func_091250(1, 0, 1);
        func_091370(1, 1);
        func_0916C8(1);
        func_091878(1);
        func_094530(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_091370(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0027AAE0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001B2474.value += D_001B2470;
            center = D_001CCC80;
            move = D_001CCC80;
            model = D_001CCC80;
            center.m[12] = D_001B2478;
            center.m[13] = item->center;
            center.m[14] = D_001B247C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001B2480;
            if (item->upright) {
                func_1036B0(&spin, D_001B2474.value);
                func_103740(&tilt, 1.5707964f);
                func_103D78(&model, &model, &center);
                if (!D_001B246C)
                    func_103D78(&model, &model, &tilt);
                func_103D78(&model, &model, &spin);
            } else {
                func_1036B0(&spin, D_001B2474.value);
                func_103D78(&model, &model, &center);
                func_103D78(&model, &model, &spin);
            }
            func_103D78(&model, &model, &move);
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
    func_07DB70();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001A1AB4->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001B246C) {
        func_077008(&model, D_0027AB20->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_08FD68(D_0027AB20->mesh->texture->scale_u, -D_0027AB20->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0211E8(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_079928(D_0027AB20->mesh, D_001F1C60, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_094530(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_097AF0();
}
