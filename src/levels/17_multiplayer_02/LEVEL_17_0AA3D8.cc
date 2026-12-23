/* RAC5 role
 * Symbol: func_0AA3D8
 * Name: DrawScreenFrame
 * Kind: descriptive
 * Subsystem: Frontend / Screens
 * Confidence: high
 * Behavior: Draws one frame of the game screens and does nothing when the
 *   screen system is off. It resets the common texture and camera state, draws
 *   the view of each of up to two cameras unless one of three modes is active,
 *   with a two color mask first when both cameras are on, then sets the 2D
 *   camera and calls the draw function of the open screen: screens 39 to 53
 *   through a table, the others through a switch, and a default screen for the
 *   rest. It restores the culling state at the end.
 * Evidence: D_00267C70 holds the number of the open screen, D_001ADFE4 is a
 *   table of 20-byte records with a draw function, and the many func_0B and
 *   func_0C callees are the draw functions of single screens. func_093A28
 *   fills 64 pixel wide columns of the mask and SetMirroring switches the
 *   mirrored display. The meaning of the modes 6, 11 and 12 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AA3D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AA3D8 */
typedef struct {
    float m[16];
} Matrix;

typedef struct DisplayList DisplayList;

typedef struct {
    char pad_00[0x54];
    DisplayList *list;
} DoubleBuffer;

typedef struct {
    char pad_00[0x10];
    int screen;
} ScreenState;

typedef struct {
    int unk_00;
    int unk_04;
    void (*draw)(void);
    int unk_0C;
    int unk_10;
} ScreenHandler;

extern "C" {
extern DoubleBuffer db_dlist;
extern unsigned char D_0018E495;
extern unsigned char D_0019789C;
extern unsigned char D_00197A08;
extern int D_00197A0C;
extern unsigned char D_0019E085;
extern float D_0019E08C;
extern float D_0019E090;
extern unsigned char D_0019E10C;
extern ScreenHandler D_001ADFE4[];
extern ScreenState D_00267C70;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int s, int t);
extern void SetMirroring__Q34scee3Psp3Gumb(int enabled);
extern void func_000880(float *position, float *size, int full);
extern void func_000BF0(unsigned int camera);
extern unsigned char func_000CB8(int camera);
extern void func_000CD8(void);
extern unsigned int func_000DC0(void);
extern void func_000E20(void);
extern void func_001008(float fov);
extern void func_0189B8(int pass);
extern void func_018DB8(unsigned int camera);
extern int func_0277B8(unsigned int bit);
extern void func_027A70(Matrix *projection, Matrix *view);
extern void func_0714A0(int run);
extern void func_085B40(int state);
extern void func_08A590(unsigned int display, Matrix *projection, Matrix *view, int camera);
extern int func_08F080(int flag);
extern void func_08F260(float u, float v);
extern void func_08F280(void);
extern void func_08F338(float u, float v);
extern void func_08F888(int a, unsigned int b);
extern void func_090748(int enable, unsigned char reference, unsigned int mode);
extern void func_090868(int enable, unsigned int mode);
extern void func_090BC0(int enable);
extern void func_093A28(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_096A38(unsigned int mode, float *offset);
extern void func_096C00(void);
extern void func_096C20(void);
extern void func_09DC30(void);
extern void func_09DC68(void);
extern void func_09DCB8(void);
extern void func_0A9A80(char *text);
extern int func_10F1A0(int port);
extern void func_0AC6A8(void);
extern void func_0AD458(void);
extern void func_0AE688(void);
extern void func_0AEF38(void);
extern void func_0AF4E8(void);
extern void func_0B04A0(void);
extern void func_0B1878(void);
extern void func_0B2168(void);
extern void func_0B2300(void);
extern void func_0B2558(void);
extern void func_0B2A90(void);
extern void func_0B2FE8(void);
extern void func_0B3620(void);
extern void func_0B40A0(void);
extern void func_0B4380(void);
extern void func_0B7D00(void);
extern void func_0B8358(void);
extern void func_0B8600(void);
extern void func_0B8758(void);
extern void func_0B9500(void);
extern void func_0BA2C8(void);
extern void func_0BAC50(void);
extern void func_0BAFB8(void);
extern void func_0BB928(void);
extern void func_0BCF58(void);
extern void func_0BD830(void);
extern void func_0BE968(void);
extern void func_0C09C0(void);
extern void func_0C2210(void);
extern void func_0C3310(void);
extern void func_0C42A0(void);
extern void func_0C4858(void);
extern void func_0C4BE0(void);
extern void func_0C50E8(void);
extern void func_11BA88(void);
}

static inline void SetFlipped(int flag)
{
    SetMirroring__Q34scee3Psp3Gumb(flag);
    ((void (*)(int))func_08F080)(flag);
}

extern "C" void func_0AA3D8(void)
{
    int mode;
    unsigned int i;
    unsigned int j;

    if (!D_0019E085)
        return;
    if (D_0019E10C)
        return;
    func_0189B8(1);
    func_08F260(1.0f, 1.0f);
    func_08F338(0.0f, 0.0f);
    func_08F280();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000BF0(0);
    func_001008(D_0019E08C);
    func_000CD8();
    if (D_00267C70.screen == 31) {
        func_09DCB8();
    } else {
        mode = func_10F1A0(0);
        if (mode != 11 && mode != 6 && mode != 12) {
            for (i = 0; i < 2; i++) {
                if (D_0018E495 && func_000CB8(i)) {
                    Matrix projection;
                    Matrix view;

                    func_000BF0(i);
                    func_000E20();
                    func_027A70(&projection, &view);
                    func_08A590(func_000DC0(), &projection, &view, i);
                }
            }
            for (j = 0; j < 2; j++) {
                if (func_000CB8(j)) {
                    func_000BF0(j);
                    func_000E20();
                    func_0714A0(0);
                    if (func_000CB8(1)) {
                        func_090748(0, 64, 5);
                        func_090BC0(1);
                        func_090868(1, 1);
                        if (j == 0) {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093A28(column * 64, position[1], 64, size[1], 0x40FF00FF, 0xFFFFFF);
                        } else {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093A28(column * 64, position[1], 64, size[1], 0x8F00, 0);
                            func_000880(position, size, 0);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093A28(column * 64, position[1], 64, size[1], 0xFF0000, 0xFFFFFF);
                        }
                        func_090868(1, 2);
                    }
                    func_018DB8(j);
                }
            }
            func_09DCB8();
        }
    }
    if (func_0277B8(4)) {
        SetFlipped(0);
        D_0019789C = 0;
        D_00197A08 = 0;
        func_085B40(D_00197A0C);
    }
    func_000BF0(0);
    func_001008(D_0019E090);
    func_000E20();
    func_096C00();
    if ((unsigned int)(D_00267C70.screen - 39) < 15) {
        D_001ADFE4[D_00267C70.screen].draw();
    } else {
        func_096A38(2, 0);
        switch (D_00267C70.screen) {
        case 1:
            func_0B9500();
            break;
        case 3:
            func_096A38(2, 0);
            /* fall through */
        case 36:
            func_11BA88();
            break;
        case 2:
            func_0B40A0();
            break;
        case 4:
            func_0C2210();
            break;
        case 5:
            func_0B04A0();
            break;
        case 6:
            func_096A38(2, 0);
            func_0B8358();
            break;
        case 7:
            func_0AE688();
            break;
        case 8:
            func_0AEF38();
            break;
        case 9:
        case 18:
            func_0BE968();
            break;
        case 10:
            func_0BA2C8();
            break;
        case 11:
            func_0C3310();
            break;
        case 21:
            func_0C42A0();
            break;
        case 22:
            func_0C4858();
            break;
        case 24:
            func_0C4BE0();
            break;
        case 12:
            func_0AC6A8();
            break;
        case 20:
            func_0AD458();
            break;
        case 13:
            func_0B2168();
            break;
        case 26:
            func_0B2300();
            break;
        case 27:
            func_0B2A90();
            break;
        case 56:
            func_0B4380();
            break;
        case 34:
            func_0B8600();
            break;
        case 35:
            func_0B2FE8();
            break;
        case 38:
            func_0B7D00();
            break;
        case 37:
            func_0B8758();
            break;
        case 28:
            func_0B2558();
            break;
        case 29:
            func_0BAC50();
            break;
        case 30:
            func_0BAFB8();
            break;
        case 31:
            func_0BB928();
            break;
        case 32:
            func_0BCF58();
            break;
        case 33:
            func_0BD830();
            break;
        case 14:
            func_0C09C0();
            break;
        case 15:
            func_0B3620();
            break;
        case 19:
            func_0C50E8();
            break;
        case 16:
            func_0B1878();
            break;
        case 17:
            func_0AF4E8();
            break;
        default:
            func_0A9A80(0);
            break;
        }
    }
    func_09DC30();
    if (func_0277B8(4)) {
        SetFlipped(1);
        D_00197A08 = 0;
        func_085B40(D_00197A0C);
    }
    func_09DC68();
    func_096C20();
    func_08F888(0, 0xFFFFFFFF);
}
