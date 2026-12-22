/* RAC5 role
 * Symbol: func_0D2440
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00335EA0 holds the loaded model and func_0D0478 the placement
 *   record of the page. D_0020D5C4 grows by D_0020D5C0 on each call and is
 *   passed to func_1220E8 as an angle, func_122178 gets a quarter turn, and
 *   func_123238 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001FCFAC and the meaning of func_023038, which fills the mask given to
 *   func_0886B8, are inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D2440; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D2440 */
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

extern Model *D_00335EA0;
extern int D_0020D5B4;
extern int D_0020D5B8;
extern unsigned char D_0020D5BC;
extern unsigned char D_0020D5BD;
extern float D_0020D5C0;
extern struct {
    float value;
} D_0020D5C4;
extern float D_0020D5C8;
extern float D_0020D5CC;
extern float D_0020D5D0;
extern Mat D_00335E60;
extern Mat D_00220D40;
extern unsigned char D_00335EA8[];
extern Screen *D_001FCFAC;
extern int D_00244BE0;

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

extern Item *func_0D0478(void);
extern void func_089330(unsigned char *, int, int, float);
extern void func_08BFA8(void);
extern void func_08A3F8(int);
extern void func_08BFF8(void);
extern void func_0A1CD8(int);
extern void func_0A1B28(unsigned);
extern void func_0A1B40(unsigned);
extern void func_0A1A48(int);
extern void func_0A1B98(int, int);
extern void func_0A1BA0(int, int);
extern void func_0A1BA8(int, int);
extern void func_0A1BB0(void);
extern void func_0A1A28(int);
extern void func_0A1CC0(int, int, int);
extern void func_0A1CE0(int, int, int, int, int);
extern void func_0A3108(int, int, int);
extern void func_0A3228(int, int);
extern void func_0A3580(int);
extern void func_0A3730(int);
extern void func_0A64D8(int, int, int, int, int, int);
extern void func_1220E8(Mat *, float);
extern void func_122178(Mat *, float);
extern void func_123238(Mat *, Mat *, Mat *);
extern void func_08CCD0(void);
extern void func_085E58(Mat *, Mesh *, int, int, int, int, int);
extern void func_0A1BB8(float, float);
extern void func_023038(unsigned short *skipped, int id, int kind, int mode);
extern void func_0886B8(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0AA518(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0D2440(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00335EA0 == 0)
        return;
    if (D_0020D5B4 == 0 && D_0020D5B8 == 0)
        return;
    item = func_0D0478();
    if (!D_0020D5BC) {
        func_089330(D_00335EA8, 0, 0, 0.033333335f);
        func_08BFA8();
        func_08A3F8(D_00335EA0->mesh->skeleton);
        func_08BFF8();
    }
    func_0A1CD8(0);
    func_0A1B28(0xFF7F7F7Fu);
    func_0A1B40(0xFFFFFFFFu);
    func_0A1A48(7);
    func_0A1B98(1, 1);
    func_0A1BA0(0, 1);
    func_0A1BA8(0, 0);
    ((void (*)(int, int, int, int))func_0A1BB0)(0, 0, 1, 0);
    func_0A1A28(9);
    func_0A1A28(4);
    func_0A1A28(0);
    func_0A1CC0(6, 0, 0xFF);
    func_0A1CE0(0, 2, 3, 0, 0);
    if (D_0020D5BD) {
        func_0A3108(1, 0, 1);
        func_0A3228(1, 1);
        func_0A3580(1);
        func_0A3730(1);
        func_0A64D8(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A3228(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_00335E60;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_0020D5C4.value += D_0020D5C0;
            center = D_00220D40;
            move = D_00220D40;
            model = D_00220D40;
            center.m[12] = D_0020D5C8;
            center.m[13] = item->center;
            center.m[14] = D_0020D5CC;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_0020D5D0;
            if (item->upright) {
                func_1220E8(&spin, D_0020D5C4.value);
                func_122178(&tilt, 1.5707964f);
                func_123238(&model, &model, &center);
                if (!D_0020D5BC)
                    func_123238(&model, &model, &tilt);
                func_123238(&model, &model, &spin);
            } else {
                func_1220E8(&spin, D_0020D5C4.value);
                func_123238(&model, &model, &center);
                func_123238(&model, &model, &spin);
            }
            func_123238(&model, &model, &move);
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
    func_08CCD0();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001FCFAC->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0020D5BC) {
        func_085E58(&model, D_00335EA0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0A1BB8(D_00335EA0->mesh->texture->scale_u, -D_00335EA0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_023038(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_0886B8(D_00335EA0->mesh, D_00244BE0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0A64D8(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0AA518();
}
