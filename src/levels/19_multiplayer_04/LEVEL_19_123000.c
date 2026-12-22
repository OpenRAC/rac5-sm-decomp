/* RAC5 role
 * Symbol: func_123000
 * Name: DrawMenuSlotModel
 * Kind: inferred
 * Subsystem: Menus / Character models
 * Confidence: medium
 * Behavior: Draws the model of one menu slot inside a screen rectangle.
 *   While the Dan skin is locked and the object is that skin, it sets blend,
 *   alpha and depth states, clears the depth of the screen, applies the slot's
 *   camera and a shifted screen matrix, and draws the mesh with the object's
 *   color word; the matrices and the rectangle are restored afterwards. In
 *   every other case it calls func_0A2A58 with the slot's camera eye and
 *   target.
 * Evidence: The test calls MEMCARD_GetDanSkinUnlocked and compares the asset
 *   id with 0x8E3943E3; func_0774F0 is GDEMESH_RenderTieMeshImmediate and
 *   func_093DC0 is UTIL_DrawFlatShadedRect by their boot names. D_001BDAE0 and
 *   D_001BDAF8 are eye and target tables indexed by the slot. The original
 *   name is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x123000; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x123000 */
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

extern Vec3 D_001BDAE0[];
extern Vec3 D_001BDAF8[];
extern Vec3 D_001BDAD0;
extern Matrix4 D_002E1FC0;
extern int D_001A5584[];

extern void func_08F718(int a);
extern void func_08F5D8(int a, int b);
extern void func_08F5E0(int a, int b);
extern void func_08F5E8(int a, int b);
extern void func_08F460(int a);
extern void func_08F700(int a, int b, int c);
extern void func_08F720(int a, int b, int c, int d, int e);
extern void func_08F4F0(int a);
extern void func_08F710(void);
extern void func_08F480(unsigned int a);
extern void func_090AE0(int a, int b, int c);
extern void func_090C00(int a, int b);
extern void func_090F58(int a);
extern void func_091108(int a);
extern void func_093DC0(short x0, short y0, short x1, short y1, unsigned int color, unsigned int mask);
extern void func_07E020(void);
extern void func_0970A8(int *r);
extern void func_097028(void);
extern void func_0774F0(void *matrix, void *model, unsigned char c, unsigned int d, unsigned char e, unsigned char f, unsigned char g);
extern void func_0A2A58(Menu *m, int *r, Vec3 *a, Vec3 *b);

void func_123000(int i, Menu *m, int *r)
{
    int box[4];

    if (((Cfg *)m->mdl)->id == (int)0x8E3943E3 && !MEMCARD_GetDanSkinUnlocked()) {
        func_08F718(0);
        func_08F5D8(1, 1);
        func_08F5E0(0, 1);
        func_08F5E8(0, 0);
        func_08F460(9);
        func_08F460(4);
        func_08F460(0);
        func_08F700(6, 0, 0xFF);
        func_08F720(0, 2, 3, 0, 0);
        func_08F4F0(0);
        func_08F460(1);
        ((void (*)(int a))func_08F710)(6);
        func_08F480(5);
        func_090AE0(1, 0, 1);
        func_090C00(1, 1);
        func_090F58(1);
        func_091108(1);
        func_093DC0(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_090C00(1, 2);
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_MatrixMode(1);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_LookAt(&D_001BDAE0[i], &D_001BDAF8[i], &D_001BDAD0);
        func_07E020();
        func_0970A8(r);
        box[0] = r[0] + 16.0f;
        box[2] = r[2] + 16.0f;
        box[1] = r[1] + 72.0f;
        box[3] = r[3] + 72.0f;
        dlib_ms_screen_matrix(&D_002E1FC0, box[0], box[1], box[2] - box[0], box[1] - box[3], 0xFFFFFF, 0);
        Gum_MatrixMode(4);
        Gum_PushMatrix();
        Gum_LoadMatrix(&D_002E1FC0);
        D_001A5584[0] = m->iA0;
        func_0774F0(m->sub, m->mdl->model, 0, 0xFFFF, 1, 0, 0);
        Gum_MatrixMode(1);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(2);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(4);
        Gum_PopMatrix();
        if (r)
            func_097028();
    } else {
        func_0A2A58(m, r, &D_001BDAE0[i], &D_001BDAF8[i]);
    }
}
