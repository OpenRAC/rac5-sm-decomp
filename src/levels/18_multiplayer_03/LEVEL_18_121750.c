/* RAC5 role
 * Symbol: func_121750
 * Name: DrawMenuSlotModel
 * Kind: inferred
 * Subsystem: Menus / Character models
 * Confidence: medium
 * Behavior: Draws the model of one menu slot inside a screen rectangle.
 *   While the Dan skin is locked and the object is that skin, it sets blend,
 *   alpha and depth states, clears the depth of the screen, applies the slot's
 *   camera and a shifted screen matrix, and draws the mesh with the object's
 *   color word; the matrices and the rectangle are restored afterwards. In
 *   every other case it calls func_0A21D8 with the slot's camera eye and
 *   target.
 * Evidence: The test calls MEMCARD_GetDanSkinUnlocked and compares the asset
 *   id with 0x8E3943E3; func_076988 is GDEMESH_RenderTieMeshImmediate and
 *   func_093540 is UTIL_DrawFlatShadedRect by their boot names. D_001BDDE8 and
 *   D_001BDE00 are eye and target tables indexed by the slot. The original
 *   name is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x121750; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x121750 */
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

extern Vec3 D_001BDDE8[];
extern Vec3 D_001BDE00[];
extern Vec3 D_001BDDD8;
extern Matrix4 D_002E21C0;
extern int D_001A5884[];

extern void func_08EE98(int a);
extern void func_08ED58(int a, int b);
extern void func_08ED60(int a, int b);
extern void func_08ED68(int a, int b);
extern void func_08EBE0(int a);
extern void func_08EE80(int a, int b, int c);
extern void func_08EEA0(int a, int b, int c, int d, int e);
extern void func_08EC70(int a);
extern void func_08EE90(void);
extern void func_08EC00(unsigned int a);
extern void func_090260(int a, int b, int c);
extern void func_090380(int a, int b);
extern void func_0906D8(int a);
extern void func_090888(int a);
extern void func_093540(short x0, short y0, short x1, short y1, unsigned int color, unsigned int mask);
extern void func_07D4B8(void);
extern void func_096828(int *r);
extern void func_0967A8(void);
extern void func_076988(void *matrix, void *model, unsigned char c, unsigned int d, unsigned char e, unsigned char f, unsigned char g);
extern void func_0A21D8(Menu *m, int *r, Vec3 *a, Vec3 *b);

void func_121750(int i, Menu *m, int *r)
{
    int box[4];

    if (((Cfg *)m->mdl)->id == (int)0x8E3943E3 && !MEMCARD_GetDanSkinUnlocked()) {
        func_08EE98(0);
        func_08ED58(1, 1);
        func_08ED60(0, 1);
        func_08ED68(0, 0);
        func_08EBE0(9);
        func_08EBE0(4);
        func_08EBE0(0);
        func_08EE80(6, 0, 0xFF);
        func_08EEA0(0, 2, 3, 0, 0);
        func_08EC70(0);
        func_08EBE0(1);
        ((void (*)(int a))func_08EE90)(6);
        func_08EC00(5);
        func_090260(1, 0, 1);
        func_090380(1, 1);
        func_0906D8(1);
        func_090888(1);
        func_093540(0, 0, 0x1E0, 0x110, 0xFF0000, 0);
        func_090380(1, 2);
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_MatrixMode(1);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_LookAt(&D_001BDDE8[i], &D_001BDE00[i], &D_001BDDD8);
        func_07D4B8();
        func_096828(r);
        box[0] = r[0] + 16.0f;
        box[2] = r[2] + 16.0f;
        box[1] = r[1] + 72.0f;
        box[3] = r[3] + 72.0f;
        dlib_ms_screen_matrix(&D_002E21C0, box[0], box[1], box[2] - box[0], box[1] - box[3], 0xFFFFFF, 0);
        Gum_MatrixMode(4);
        Gum_PushMatrix();
        Gum_LoadMatrix(&D_002E21C0);
        D_001A5884[0] = m->iA0;
        func_076988(m->sub, m->mdl->model, 0, 0xFFFF, 1, 0, 0);
        Gum_MatrixMode(1);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(2);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(4);
        Gum_PopMatrix();
        if (r)
            func_0967A8();
    } else {
        func_0A21D8(m, r, &D_001BDDE8[i], &D_001BDE00[i]);
    }
}
