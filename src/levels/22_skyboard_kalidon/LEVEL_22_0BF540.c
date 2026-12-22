/* RAC5 role
 * Symbol: func_0BF540
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00282660 holds the loaded model and func_0BD580 the placement
 *   record of the page. D_00163944 grows by D_00163940 on each call and is
 *   passed to func_0FD030 as an angle, func_0FD0C0 gets a quarter turn, and
 *   func_0FD6F8 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_0015332C and the meaning of func_01E778, which fills the mask given to
 *   func_079768, are inferred.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BF540; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BF540 */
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

extern Model *D_00282660;
extern int D_00163934;
extern int D_00163938;
extern unsigned char D_0016393C;
extern unsigned char D_0016393D;
extern float D_00163940;
extern struct {
    float value;
} D_00163944;
extern float D_00163948;
extern float D_0016394C;
extern float D_00163950;
extern Mat D_00282620;
extern Mat D_00175240;
extern unsigned char D_00282668[];
extern Screen *D_0015332C;
extern int D_001913E0;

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

extern Item *func_0BD580(void);
extern void func_07A378(unsigned char *, int, int, float);
extern void func_07CFF0(void);
extern void func_07B440(int);
extern void func_07D040(void);
extern void func_08F238(int);
extern void func_08F088(unsigned);
extern void func_08F0A0(unsigned);
extern void func_08EFA8(int);
extern void func_08F0F8(int, int);
extern void func_08F100(int, int);
extern void func_08F108(int, int);
extern void func_08F110(void);
extern void func_08EF88(int);
extern void func_08F220(int, int, int);
extern void func_08F240(int, int, int, int, int);
extern void func_090600(int, int, int);
extern void func_090720(int, int);
extern void func_090A78(int);
extern void func_090C28(int);
extern void func_0939D0(int, int, int, int, int, int);
extern void func_0FD030(Mat *, float);
extern void func_0FD0C0(Mat *, float);
extern void func_0FD6F8(Mat *, Mat *, Mat *);
extern void func_07D970(void);
extern void func_076F08(Mat *, Mesh *, int, int, int, int, int);
extern void func_08F118(float, float);
extern void func_01E778(unsigned short *skipped, int id, int kind, int mode);
extern void func_079768(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_097A10(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0BF540(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00282660 == 0)
        return;
    if (D_00163934 == 0 && D_00163938 == 0)
        return;
    item = func_0BD580();
    if (!D_0016393C) {
        func_07A378(D_00282668, 0, 0, 0.033333335f);
        func_07CFF0();
        func_07B440(D_00282660->mesh->skeleton);
        func_07D040();
    }
    func_08F238(0);
    func_08F088(0xFF7F7F7Fu);
    func_08F0A0(0xFFFFFFFFu);
    func_08EFA8(7);
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    ((void (*)(int, int, int, int))func_08F110)(0, 0, 1, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 0xFF);
    func_08F240(0, 2, 3, 0, 0);
    if (D_0016393D) {
        func_090600(1, 0, 1);
        func_090720(1, 1);
        func_090A78(1);
        func_090C28(1);
        func_0939D0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_090720(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_00282620;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_00163944.value += D_00163940;
            center = D_00175240;
            move = D_00175240;
            model = D_00175240;
            center.m[12] = D_00163948;
            center.m[13] = item->center;
            center.m[14] = D_0016394C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_00163950;
            if (item->upright) {
                func_0FD030(&spin, D_00163944.value);
                func_0FD0C0(&tilt, 1.5707964f);
                func_0FD6F8(&model, &model, &center);
                if (!D_0016393C)
                    func_0FD6F8(&model, &model, &tilt);
                func_0FD6F8(&model, &model, &spin);
            } else {
                func_0FD030(&spin, D_00163944.value);
                func_0FD6F8(&model, &model, &center);
                func_0FD6F8(&model, &model, &spin);
            }
            func_0FD6F8(&model, &model, &move);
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
    func_07D970();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_0015332C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0016393C) {
        func_076F08(&model, D_00282660->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_08F118(D_00282660->mesh->texture->scale_u, -D_00282660->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_01E778(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_079768(D_00282660->mesh, D_001913E0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0939D0(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_097A10();
}
