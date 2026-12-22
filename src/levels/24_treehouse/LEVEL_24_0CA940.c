/* RAC5 role
 * Symbol: func_0CA940
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_002F8960 holds the loaded model and func_0C8980 the placement
 *   record of the page. D_001D5244 grows by D_001D5240 on each call and is
 *   passed to func_119D90 as an angle, func_119E20 gets a quarter turn, and
 *   func_11AEE0 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_001C4C2C and the meaning of func_0215B0, which fills the mask given to
 *   func_0815F0, are inferred.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CA940; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CA940 */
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

extern Model *D_002F8960;
extern int D_001D5234;
extern int D_001D5238;
extern unsigned char D_001D523C;
extern unsigned char D_001D523D;
extern float D_001D5240;
extern struct {
    float value;
} D_001D5244;
extern float D_001D5248;
extern float D_001D524C;
extern float D_001D5250;
extern Mat D_002F8920;
extern Mat D_001E8B40;
extern unsigned char D_002F8968[];
extern Screen *D_001C4C2C;
extern int D_002076E0;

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

extern Item *func_0C8980(void);
extern void func_082200(unsigned char *, int, int, float);
extern void func_084E78(void);
extern void func_0832C8(int);
extern void func_084EC8(void);
extern void func_09A438(int);
extern void func_09A288(unsigned);
extern void func_09A2A0(unsigned);
extern void func_09A1A8(int);
extern void func_09A2F8(int, int);
extern void func_09A300(int, int);
extern void func_09A308(int, int);
extern void func_09A310(void);
extern void func_09A188(int);
extern void func_09A420(int, int, int);
extern void func_09A440(int, int, int, int, int);
extern void func_09B868(int, int, int);
extern void func_09B988(int, int);
extern void func_09BCE0(int);
extern void func_09BE90(int);
extern void func_09EC38(int, int, int, int, int, int);
extern void func_119D90(Mat *, float);
extern void func_119E20(Mat *, float);
extern void func_11AEE0(Mat *, Mat *, Mat *);
extern void func_0859A0(void);
extern void func_07ED90(Mat *, Mesh *, int, int, int, int, int);
extern void func_09A318(float, float);
extern void func_0215B0(unsigned short *skipped, int id, int kind, int mode);
extern void func_0815F0(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0A2C78(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0CA940(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_002F8960 == 0)
        return;
    if (D_001D5234 == 0 && D_001D5238 == 0)
        return;
    item = func_0C8980();
    if (!D_001D523C) {
        func_082200(D_002F8968, 0, 0, 0.033333335f);
        func_084E78();
        func_0832C8(D_002F8960->mesh->skeleton);
        func_084EC8();
    }
    func_09A438(0);
    func_09A288(0xFF7F7F7Fu);
    func_09A2A0(0xFFFFFFFFu);
    func_09A1A8(7);
    func_09A2F8(1, 1);
    func_09A300(0, 1);
    func_09A308(0, 0);
    ((void (*)(int, int, int, int))func_09A310)(0, 0, 1, 0);
    func_09A188(9);
    func_09A188(4);
    func_09A188(0);
    func_09A420(6, 0, 0xFF);
    func_09A440(0, 2, 3, 0, 0);
    if (D_001D523D) {
        func_09B868(1, 0, 1);
        func_09B988(1, 1);
        func_09BCE0(1);
        func_09BE90(1);
        func_09EC38(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_09B988(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_002F8920;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_001D5244.value += D_001D5240;
            center = D_001E8B40;
            move = D_001E8B40;
            model = D_001E8B40;
            center.m[12] = D_001D5248;
            center.m[13] = item->center;
            center.m[14] = D_001D524C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_001D5250;
            if (item->upright) {
                func_119D90(&spin, D_001D5244.value);
                func_119E20(&tilt, 1.5707964f);
                func_11AEE0(&model, &model, &center);
                if (!D_001D523C)
                    func_11AEE0(&model, &model, &tilt);
                func_11AEE0(&model, &model, &spin);
            } else {
                func_119D90(&spin, D_001D5244.value);
                func_11AEE0(&model, &model, &center);
                func_11AEE0(&model, &model, &spin);
            }
            func_11AEE0(&model, &model, &move);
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
    func_0859A0();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_001C4C2C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_001D523C) {
        func_07ED90(&model, D_002F8960->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_09A318(D_002F8960->mesh->texture->scale_u, -D_002F8960->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_0215B0(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_0815F0(D_002F8960->mesh, D_002076E0, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_09EC38(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A2C78();
}
