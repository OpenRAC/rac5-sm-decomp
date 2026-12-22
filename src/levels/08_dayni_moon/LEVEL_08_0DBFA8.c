/* RAC5 role
 * Symbol: func_0DBFA8
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: HUD / Preview model
 * Confidence: high
 * Behavior: Draws the turning model of the current menu page. It sets up the
 *   drawing state, clears a screen area when asked, builds the matrix from the
 *   angle and the placement of the page, looks at it from four units away,
 *   scales it for the screen shape and draws the mesh either in full or as a
 *   skinned mesh with some parts left out.
 * Evidence: D_0037BD20 holds the loaded model and func_0D9FE0 the placement
 *   record of the page. D_0024D484 grows by D_0024D480 on each call and is
 *   passed to func_135110 as an angle, func_1351A0 gets a quarter turn, and
 *   func_1363B8 multiplies the matrices. The factor 4/3 for wide screens in
 *   D_0023CB2C and the meaning of func_023F50, which fills the mask given to
 *   func_0904B8, are inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DBFA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DBFA8 */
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

extern Model *D_0037BD20;
extern int D_0024D474;
extern int D_0024D478;
extern unsigned char D_0024D47C;
extern unsigned char D_0024D47D;
extern float D_0024D480;
extern struct {
    float value;
} D_0024D484;
extern float D_0024D488;
extern float D_0024D48C;
extern float D_0024D490;
extern Mat D_0037BCE0;
extern Mat D_00261A40;
extern unsigned char D_0037BD28[];
extern Screen *D_0023CB2C;
extern int D_0028AA60;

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

extern Item *func_0D9FE0(void);
extern void func_0910C8(unsigned char *, int, int, float);
extern void func_093D40(void);
extern void func_092190(int);
extern void func_093D90(void);
extern void func_0AB4B8(int);
extern void func_0AB308(unsigned);
extern void func_0AB320(unsigned);
extern void func_0AB228(int);
extern void func_0AB378(int, int);
extern void func_0AB380(int, int);
extern void func_0AB388(int, int);
extern void func_0AB390(void);
extern void func_0AB208(int);
extern void func_0AB4A0(int, int, int);
extern void func_0AB4C0(int, int, int, int, int);
extern void func_0AC8E8(int, int, int);
extern void func_0ACA08(int, int);
extern void func_0ACD60(int);
extern void func_0ACF10(int);
extern void func_0AFCB8(int, int, int, int, int, int);
extern void func_135110(Mat *, float);
extern void func_1351A0(Mat *, float);
extern void func_1363B8(Mat *, Mat *, Mat *);
extern void func_094880(void);
extern void func_08DB40(Mat *, Mesh *, int, int, int, int, int);
extern void func_0AB398(float, float);
extern void func_023F50(unsigned short *skipped, int id, int kind, int mode);
extern void func_0904B8(Mesh *mesh, int matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_0B3D38(void);

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_0DBFA8(void)
{
    Mat model;
    Item *item;
    float size;

    if (D_0037BD20 == 0)
        return;
    if (D_0024D474 == 0 && D_0024D478 == 0)
        return;
    item = func_0D9FE0();
    if (!D_0024D47C) {
        func_0910C8(D_0037BD28, 0, 0, 0.033333335f);
        func_093D40();
        func_092190(D_0037BD20->mesh->skeleton);
        func_093D90();
    }
    func_0AB4B8(0);
    func_0AB308(0xFF7F7F7Fu);
    func_0AB320(0xFFFFFFFFu);
    func_0AB228(7);
    func_0AB378(1, 1);
    func_0AB380(0, 1);
    func_0AB388(0, 0);
    ((void (*)(int, int, int, int))func_0AB390)(0, 0, 1, 0);
    func_0AB208(9);
    func_0AB208(4);
    func_0AB208(0);
    func_0AB4A0(6, 0, 0xFF);
    func_0AB4C0(0, 2, 3, 0, 0);
    if (D_0024D47D) {
        func_0AC8E8(1, 0, 1);
        func_0ACA08(1, 1);
        func_0ACD60(1);
        func_0ACF10(1);
        func_0AFCB8(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_0ACA08(1, 2);
    }
    MatrixMode(2);
    PushMatrix();
    model = D_0037BCE0;
    {
        {
            Mat center;
            Mat move;
            Mat spin;
            Mat tilt;

            D_0024D484.value += D_0024D480;
            center = D_00261A40;
            move = D_00261A40;
            model = D_00261A40;
            center.m[12] = D_0024D488;
            center.m[13] = item->center;
            center.m[14] = D_0024D48C;
            move.m[12] = item->x;
            move.m[13] = item->y;
            move.m[14] = D_0024D490;
            if (item->upright) {
                func_135110(&spin, D_0024D484.value);
                func_1351A0(&tilt, 1.5707964f);
                func_1363B8(&model, &model, &center);
                if (!D_0024D47C)
                    func_1363B8(&model, &model, &tilt);
                func_1363B8(&model, &model, &spin);
            } else {
                func_135110(&spin, D_0024D484.value);
                func_1363B8(&model, &model, &center);
                func_1363B8(&model, &model, &spin);
            }
            func_1363B8(&model, &model, &move);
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
    func_094880();
    size = 1.0f;
    if (item->scale != 0.0f)
        size = item->scale;
    {
        Vec3 scale;

        memset(&scale, 0, sizeof(scale));
        scale.x = size;
        scale.y = size;
        scale.z = size;
        if (D_0023CB2C->wide)
            scale.x = size * 1.3333332f;
        Scale(&scale);
    }
    if (D_0024D47C) {
        func_08DB40(&model, D_0037BD20->mesh, 0, 0xFFFF, 1, 0, 0);
    } else {
        struct {
            unsigned short bits;
        } skipped;
        float length;

        func_0AB398(D_0037BD20->mesh->texture->scale_u, -D_0037BD20->mesh->texture->scale_v);
        skipped.bits = 0;
        if (item->parts)
            func_023F50(&skipped.bits, item->parts, -1, -1);
        length = Length(&model.m[8]);
        func_0904B8(D_0037BD20->mesh, D_0028AA60, 0, skipped.bits, 1, 0, 0.0f, 0.0f, 1.0f / length, 0, 0);
    }
    func_0AFCB8(0, 0, 1, 1, 0xFF0000, 0);
    MatrixMode(1);
    PopMatrix();
    UpdateMatrix();
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0B3D38();
}
