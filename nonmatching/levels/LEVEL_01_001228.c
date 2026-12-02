/* USA LEVEL_01.REL:0x001228. Applies the camera viewport and screen matrix.
 * Adapted from src/levels/16_multiplayer_01/LEVEL_16_000E20.c for Pokitaru.
 * Pinned USA Pokitaru link reproduces all 328 body bytes.
 * Reuse the accepted display body and verify the other level bindings.
 * Resolve the cull-plane builder declaration before the complete-program check.
 */
typedef struct DisplayView {
    char pad_00[0x80];
    float f_80;
    float f_84;
    float f_88;
    float f_8C;
    char pad_90[0x64];
    float f_F4;
    float f_F8;
    char pad_FC[0x10];
    float f_10C;
    float f_110;
} DisplayView;

extern DisplayView *D_001EF248;
extern float D_0022B890[16];

extern void Dlib_ScreenMatrix(float *m, int a, int b, int c, int d, int e, int f) __asm__("dlib_ms_screen_matrix__FPfiiiiii");
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");

void func_07B338(DisplayView *cam);
void func_07B360(float a, float b, float c, float d);
void func_07BFE8(void);
void func_07B628(void *unused, const void *view, const void *projection,
                 void *visibility);
void func_07B380(char *a);
void func_0A5D70(int a, int b, int c, int d);
void func_0A5D20(int a, int b);
void func_0A1C30(void);

void func_001228(void)
{
    int k;
    int vx;
    int vy;
    int w;
    int h;
    int x;

    k = 0x1000;
    func_07B338(D_001EF248);
    func_07B360(D_001EF248->f_F4, D_001EF248->f_F8, D_001EF248->f_10C, D_001EF248->f_110);
    func_07BFE8();
    func_07B628(0, 0, 0, 0);
    func_07B380(0);
    w = (int)D_001EF248->f_8C;
    h = (int)D_001EF248->f_88;
    x = (int)D_001EF248->f_84;
    vy = (k - w) / 2 - x;
    vx = (k - h) / 2;
    func_0A5D70(0x800, 0x800, h, w);
    func_0A5D20(vx, vy);
    Dlib_ScreenMatrix(D_0022B890, (int)D_001EF248->f_80, (int)D_001EF248->f_84, (int)D_001EF248->f_88, (int)-D_001EF248->f_8C, 0xFFFFFF, 0);
    Gum_MatrixMode(4);
    Gum_LoadMatrix(D_0022B890);
    func_0A1C30();
}
