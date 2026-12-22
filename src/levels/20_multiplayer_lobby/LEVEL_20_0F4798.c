/* RAC5 role
 * Symbol: func_0F4798
 * Name: DrawMenuSlotModel
 * Kind: inferred
 * Subsystem: Menus / Character models
 * Confidence: medium
 * Behavior: Draws the model of one menu slot inside a screen rectangle.
 *   While the Dan skin is locked and the object is that skin, it sets blend,
 *   alpha and depth states, clears the depth of the screen, applies the slot's
 *   camera and a shifted screen matrix, and draws the mesh with the object's
 *   color word; the matrices and the rectangle are restored afterwards. In
 *   every other case it calls func_08D8C0 with the slot's camera eye and
 *   target.
 * Evidence: The test calls MEMCARD_GetDanSkinUnlocked and compares the asset
 *   id with 0x8E3943E3; func_064C78 is GDEMESH_RenderTieMeshImmediate and
 *   func_07EC28 is UTIL_DrawFlatShadedRect by their boot names. D_0011F008 and
 *   D_0011F020 are eye and target tables indexed by the slot. The original
 *   name is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F4798; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F4798 */
typedef struct {
    float m[4][4];
} Matrix4;

typedef struct {
    float v[3];
} Vec3;

typedef struct {
    char pad0[0x20];
    int id;
    char pad24[0x3C];
} Cfg;

typedef struct {
    char pad0[4];
    void *model;
} Mdl;

typedef struct {
    char pad0[0x5C];
    char sub[0x44];
    int iA0;
    char padA4[8];
    Mdl *mdl;
} Menu;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(const Matrix4 *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LookAt(const Vec3 *eye, const Vec3 *at, const Vec3 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern int MEMCARD_GetDanSkinUnlocked(void) __asm__("MEMCARD_GetDanSkinUnlocked__Fv");
extern void dlib_ms_screen_matrix(Matrix4 *m, int x, int y, int w, int h, int c, int d) __asm__("dlib_ms_screen_matrix__FPfiiiiii");

extern Vec3 D_0011F008[];
extern Vec3 D_0011F020[];
extern Vec3 D_0011EFF8;
extern Matrix4 D_00205380;
extern int D_00106AE4[];

extern void func_07A580(int a);
extern void func_07A440(int a, int b);
extern void func_07A448(int a, int b);
extern void func_07A450(int a, int b);
extern void func_07A2C8(int a);
extern void func_07A568(int a, int b, int c);
extern void func_07A588(int a, int b, int c, int d, int e);
extern void func_07A358(int a);
extern void func_07A578(void);
extern void func_07A2E8(unsigned int a);
extern void func_07B948(int a, int b, int c);
extern void func_07BA68(int a, int b);
extern void func_07BDC0(int a);
extern void func_07BF70(int a);
extern void func_07EC28(short x0, short y0, short x1, short y1, unsigned int color, unsigned int mask);
extern void func_06B7A8(void);
extern void func_081F10(int *r);
extern void func_081E90(void);
extern void func_064C78(void *matrix, void *model, unsigned char c, unsigned int d, unsigned char e, unsigned char f, unsigned char g);
extern void func_08D8C0(Menu *m, int *r, Vec3 *a, Vec3 *b);

void func_0F4798(int i, Menu *m, int *r)
{
    int box[4];

    if (((Cfg *)m->mdl)->id == (int)0x8E3943E3 && !MEMCARD_GetDanSkinUnlocked()) {
        func_07A580(0);
        func_07A440(1, 1);
        func_07A448(0, 1);
        func_07A450(0, 0);
        func_07A2C8(9);
        func_07A2C8(4);
        func_07A2C8(0);
        func_07A568(6, 0, 0xFF);
        func_07A588(0, 2, 3, 0, 0);
        func_07A358(0);
        func_07A2C8(1);
        ((void (*)(int a))func_07A578)(6);
        func_07A2E8(5);
        func_07B948(1, 0, 1);
        func_07BA68(1, 1);
        func_07BDC0(1);
        func_07BF70(1);
        func_07EC28(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_07BA68(1, 2);
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_MatrixMode(1);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_LookAt(&D_0011F008[i], &D_0011F020[i], &D_0011EFF8);
        func_06B7A8();
        func_081F10(r);
        box[0] = r[0] + 16.0f;
        box[2] = r[2] + 16.0f;
        box[1] = r[1] + 72.0f;
        box[3] = r[3] + 72.0f;
        dlib_ms_screen_matrix(&D_00205380, box[0], box[1], box[2] - box[0], box[1] - box[3], 0xFFFFFF, 0);
        Gum_MatrixMode(4);
        Gum_PushMatrix();
        Gum_LoadMatrix(&D_00205380);
        D_00106AE4[0] = m->iA0;
        func_064C78(m->sub, m->mdl->model, 0, 0xFFFF, 1, 0, 0);
        Gum_MatrixMode(1);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(2);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(4);
        Gum_PopMatrix();
        if (r)
            func_081E90();
    } else {
        func_08D8C0(m, r, &D_0011F008[i], &D_0011F020[i]);
    }
}
