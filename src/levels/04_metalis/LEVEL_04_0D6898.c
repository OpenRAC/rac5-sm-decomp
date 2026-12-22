/* RAC5 role
 * Symbol: func_0D6898
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_003472A0 holds the loaded model and func_0D48D0 the placement
 *   record of the page. D_0021DA84 grows by D_0021DA80 on each call and is
 *   passed to func_12FCE8 as an angle, func_12FD78 gets a quarter turn, and
 *   func_1310E8 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_0020D12C and the meaning of func_0234B8, which fills the mask given to
 *   func_08B658, are inferred.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D6898; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D6898 */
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

extern Model *D_003472A0;
extern int D_0021DA74;
extern int D_0021DA78;
extern unsigned char D_0021DA7C;
extern unsigned char D_0021DA7D;
extern float D_0021DA80;
extern struct {
    float value;
} D_0021DA84;
extern float D_0021DA88;
extern float D_0021DA8C;
extern float D_0021DA90;
extern Mat D_00347260;
extern Mat D_00231740;
extern unsigned char D_003472A8[];
extern Screen *D_0020D12C;
extern int D_00255FE0;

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

extern Item *func_0D48D0(void);
extern void func_08C268(unsigned char *, int, int, float);
extern void func_08EEE0(void);
extern void func_08D330(int);
extern void func_08EF30(void);
extern void func_0A5DD0(int);
extern void func_0A5C20(unsigned);
extern void func_0A5C38(unsigned);
extern void func_0A5B40(int);
extern void func_0A5C90(int, int);
extern void func_0A5C98(int, int);
extern void func_0A5CA0(int, int);
extern void func_0A5CA8(void);
extern void func_0A5B20(int);
extern void func_0A5DB8(int, int, int);
extern void func_0A5DD8(int, int, int, int, int);
extern void func_0A7200(int, int, int);
extern void func_0A7320(int, int);
extern void func_0A7678(int);
extern void func_0A7828(int);
extern void func_0AA5D0(int, int, int, int, int, int);
extern void func_12FCE8(Mat *, float);
extern void func_12FD78(Mat *, float);
extern void func_1310E8(Mat *, Mat *, Mat *);
extern void func_08FA58(void);
extern void func_088D88(Mat *, Mesh *, int, int, int, int, int);
extern void func_0A5CB0(float, float);
extern void func_0234B8(unsigned short *skipped, int id, int kind, int mode);
extern void func_08B658(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0AE650(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0D6898(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_003472A0 == 0)
        return;
    if (D_0021DA74 == 0 && D_0021DA78 == 0)
        return;
    item = func_0D48D0();
    if (!D_0021DA7C) {
        func_08C268(D_003472A8, 0, 0, 0.033333335f);
        func_08EEE0();
        func_08D330(D_003472A0->mesh->skeleton);
        func_08EF30();
    }
    func_0A5DD0(0);
    func_0A5C20(0xFF7F7F7Fu);
    func_0A5C38(0xFFFFFFFFu);
    func_0A5B40(7);
    func_0A5C90(1, 1);
    func_0A5C98(0, 1);
    func_0A5CA0(0, 0);
    ((void (*)(int, int, int, int))func_0A5CA8)(0, 0, 1, 0);
    func_0A5B20(9);
    func_0A5B20(4);
    func_0A5B20(0);
    func_0A5DB8(6, 0, 0xFF);
    func_0A5DD8(0, 2, 3, 0, 0);
    if (D_0021DA7D) {
        func_0A7200(1, 0, 1);
        func_0A7320(1, 1);
        func_0A7678(1);
        func_0A7828(1);
        func_0AA5D0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A7320(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_00347260;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_0021DA84.value += D_0021DA80;
            center = D_00231740;
            move = D_00231740;
            model = D_00231740;
            center.m[12] = D_0021DA88;
            center.m[13] = item->center;
            center.m[14] = D_0021DA8C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_0021DA90;
            if (item->upright) {
                func_12FCE8(&spin, D_0021DA84.value);
                func_12FD78(&tilt, 1.5707964f);
                func_1310E8(&model, &model, &center);
                if (!D_0021DA7C)
                    func_1310E8(&model, &model, &tilt);
                func_1310E8(&model, &model, &spin);
            } else {
                func_12FCE8(&spin, D_0021DA84.value);
                func_1310E8(&model, &model, &center);
                func_1310E8(&model, &model, &spin);
            }
            func_1310E8(&model, &model, &move);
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
    func_08FA58();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_0020D12C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0021DA7C) {
        func_088D88(&model, D_003472A0->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0A5CB0(D_003472A0->mesh->texture->scale_u, -D_003472A0->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0234B8(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_08B658(D_003472A0->mesh, D_00255FE0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0AA5D0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0AE650();
}
