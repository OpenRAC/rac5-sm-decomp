/* RAC5 role
 * Symbol: func_0CF5A8
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_00318960 holds the loaded model and func_0CD5E0 the placement
 *   record of the page. D_001F3944 grows by D_001F3940 on each call and is
 *   passed to func_11FB48 as an angle, func_11FBD8 gets a quarter turn, and
 *   func_120DF0 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001E332C and the meaning of func_0227D0, which fills the mask given to
 *   func_085CA8, are inferred.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CF5A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CF5A8 */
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

extern Model *D_00318960;
extern int D_001F3934;
extern int D_001F3938;
extern unsigned char D_001F393C;
extern unsigned char D_001F393D;
extern float D_001F3940;
extern struct {
    float value;
} D_001F3944;
extern float D_001F3948;
extern float D_001F394C;
extern float D_001F3950;
extern Mat D_00318920;
extern Mat D_00206CC0;
extern unsigned char D_00318968[];
extern Screen *D_001E332C;
extern int D_002276A0;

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

extern Item *func_0CD5E0(void);
extern void func_0868B8(unsigned char *, int, int, float);
extern void func_089530(void);
extern void func_087980(int);
extern void func_089580(void);
extern void func_09F180(int);
extern void func_09EFC0(unsigned);
extern void func_09EFD8(unsigned);
extern void func_09EEE0(int);
extern void func_09F038(int, int);
extern void func_09F040(int, int);
extern void func_09F048(int, int);
extern void func_09F050(int, int, int, int);
extern void func_09EEC0(int);
extern void func_09F160(int, int, int);
extern void func_09F188(int, int, int, int, int);
extern void func_0A05B0(int, int, int);
extern void func_0A06D0(int, int);
extern void func_0A0A28(int);
extern void func_0A0BD8(int);
extern void func_0A3980(int, int, int, int, int, int);
extern void func_11FB48(Mat *, float);
extern void func_11FBD8(Mat *, float);
extern void func_120DF0(Mat *, Mat *, Mat *);
extern void func_08A058(void);
extern void func_083448(Mat *, Mesh *, int, int, int, int, int);
extern void func_09F058(float, float);
extern void func_0227D0(unsigned short *skipped, int id, int kind, int mode);
extern void func_085CA8(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A79C0(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0CF5A8(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_00318960 == 0)
        return;
    if (D_001F3934 == 0 && D_001F3938 == 0)
        return;
    item = func_0CD5E0();
    if (!D_001F393C) {
        func_0868B8(D_00318968, 0, 0, 0.033333335f);
        func_089530();
        func_087980(D_00318960->mesh->skeleton);
        func_089580();
    }
    func_09F180(0);
    func_09EFC0(0xFF7F7F7Fu);
    func_09EFD8(0xFFFFFFFFu);
    func_09EEE0(7);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09F050(0, 0, 1, 0);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0, 0xFF);
    func_09F188(0, 2, 3, 0, 0);
    if (D_001F393D) {
        func_0A05B0(1, 0, 1);
        func_0A06D0(1, 1);
        func_0A0A28(1);
        func_0A0BD8(1);
        func_0A3980(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0A06D0(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_00318920;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001F3944.value += D_001F3940;
            center = D_00206CC0;
            move = D_00206CC0;
            model = D_00206CC0;
            center.m[12] = D_001F3948;
            center.m[13] = item->center;
            center.m[14] = D_001F394C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001F3950;
            if (item->upright) {
                func_11FB48(&spin, D_001F3944.value);
                func_11FBD8(&tilt, 1.5707964f);
                func_120DF0(&model, &model, &center);
                if (!D_001F393C)
                    func_120DF0(&model, &model, &tilt);
                func_120DF0(&model, &model, &spin);
            } else {
                func_11FB48(&spin, D_001F3944.value);
                func_120DF0(&model, &model, &center);
                func_120DF0(&model, &model, &spin);
            }
            func_120DF0(&model, &model, &move);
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
    func_08A058();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001E332C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001F393C) {
        func_083448(&model, D_00318960->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_09F058(D_00318960->mesh->texture->scale_u, -D_00318960->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0227D0(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_085CA8(D_00318960->mesh, D_002276A0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0A3980(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A79C0();
}
