/* RAC5 role
 * Symbol: func_0A9E70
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
 * Evidence: D_00276CF0 holds the number of the open screen, D_001BBE6C is a
 *   table of 20-byte records with a draw function, and the many func_0B and
 *   func_0C callees are the draw functions of single screens. func_093540
 *   fills 64 pixel wide columns of the mask and SetMirroring switches the
 *   mirrored display. The meaning of the modes 6, 11 and 12 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A9E70; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A9E70 */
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
extern unsigned char D_0019C315;
extern unsigned char D_001A571C;
extern unsigned char D_001A5888;
extern int D_001A588C;
extern unsigned char D_001ABF05;
extern float D_001ABF0C;
extern float D_001ABF10;
extern unsigned char D_001ABF8C;
extern ScreenHandler D_001BBE6C[];
extern ScreenState D_00276CF0;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int s, int t);
extern void SetMirroring__Q34scee3Psp3Gumb(int enabled);
extern void func_000880(float *position, float *size, int full);
extern void func_000BF0(unsigned int camera);
extern unsigned char func_000CB8(int camera);
extern void func_000CD8(void);
extern unsigned int func_000E30(void);
extern void func_000E90(void);
extern void func_001078(float fov);
extern void func_018680(int pass);
extern void func_018A80(unsigned int camera);
extern int func_0273E8(unsigned int bit);
extern void func_0276A0(Matrix *projection, Matrix *view);
extern void func_070420(int run);
extern void func_084A48(int state);
extern void func_089498(unsigned int display, Matrix *projection, Matrix *view, int camera);
extern int func_08EBA0(int flag);
extern void func_08ED78(float u, float v);
extern void func_08ED98(void);
extern void func_08EE50(float u, float v);
extern void func_08F3A0(int a, unsigned int b);
extern void func_090260(int enable, unsigned char reference, unsigned int mode);
extern void func_090380(int enable, unsigned int mode);
extern void func_0906D8(int enable);
extern void func_093540(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_096550(unsigned int mode, float *offset);
extern void func_096718(void);
extern void func_096738(void);
extern void func_09D748(void);
extern void func_09D780(void);
extern void func_09D7D0(void);
extern void func_0A9518(char *text);
extern int func_10E8D8(int port);
extern void func_0AC140(void);
extern void func_0ACEF0(void);
extern void func_0AE120(void);
extern void func_0AE9D0(void);
extern void func_0AEF80(void);
extern void func_0AFF38(void);
extern void func_0B1310(void);
extern void func_0B1C00(void);
extern void func_0B1D98(void);
extern void func_0B1FF0(void);
extern void func_0B2528(void);
extern void func_0B2A80(void);
extern void func_0B30B8(void);
extern void func_0B3B38(void);
extern void func_0B3E18(void);
extern void func_0B7798(void);
extern void func_0B7DF0(void);
extern void func_0B8098(void);
extern void func_0B81F0(void);
extern void func_0B8F98(void);
extern void func_0B9D60(void);
extern void func_0BA6E8(void);
extern void func_0BAA50(void);
extern void func_0BB3C0(void);
extern void func_0BC9F0(void);
extern void func_0BD2C8(void);
extern void func_0BE400(void);
extern void func_0C0458(void);
extern void func_0C1CA8(void);
extern void func_0C2DA8(void);
extern void func_0C3D38(void);
extern void func_0C42F0(void);
extern void func_0C4678(void);
extern void func_0C4B80(void);
extern void func_11B100(void);
}

static inline void SetFlipped(int flag)
{
    SetMirroring__Q34scee3Psp3Gumb(flag);
    ((void (*)(int))func_08EBA0)(flag);
}

extern "C" void func_0A9E70(void)
{
    int mode;
    unsigned int i;
    unsigned int j;

    if (!D_001ABF05)
        return;
    if (D_001ABF8C)
        return;
    func_018680(1);
    func_08ED78(1.0f, 1.0f);
    func_08EE50(0.0f, 0.0f);
    func_08ED98();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000BF0(0);
    func_001078(D_001ABF0C);
    func_000CD8();
    if (D_00276CF0.screen == 31) {
        func_09D7D0();
    } else {
        mode = func_10E8D8(0);
        if (mode != 11 && mode != 6 && mode != 12) {
            for (i = 0; i < 2; i++) {
                if (D_0019C315 && func_000CB8(i)) {
                    Matrix projection;
                    Matrix view;

                    func_000BF0(i);
                    func_000E90();
                    func_0276A0(&projection, &view);
                    func_089498(func_000E30(), &projection, &view, i);
                }
            }
            for (j = 0; j < 2; j++) {
                if (func_000CB8(j)) {
                    func_000BF0(j);
                    func_000E90();
                    func_070420(0);
                    if (func_000CB8(1)) {
                        func_090260(0, 64, 5);
                        func_0906D8(1);
                        func_090380(1, 1);
                        if (j == 0) {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093540(column * 64, position[1], 64, size[1], 0x40FF00FF, 0xFFFFFF);
                        } else {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093540(column * 64, position[1], 64, size[1], 0x8F00, 0);
                            func_000880(position, size, 0);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093540(column * 64, position[1], 64, size[1], 0xFF0000, 0xFFFFFF);
                        }
                        func_090380(1, 2);
                    }
                    func_018A80(j);
                }
            }
            func_09D7D0();
        }
    }
    if (func_0273E8(4)) {
        SetFlipped(0);
        D_001A571C = 0;
        D_001A5888 = 0;
        func_084A48(D_001A588C);
    }
    func_000BF0(0);
    func_001078(D_001ABF10);
    func_000E90();
    func_096718();
    if ((unsigned int)(D_00276CF0.screen - 39) < 15) {
        D_001BBE6C[D_00276CF0.screen].draw();
    } else {
        func_096550(2, 0);
        switch (D_00276CF0.screen) {
        case 1:
            func_0B8F98();
            break;
        case 3:
            func_096550(2, 0);
            /* fall through */
        case 36:
            func_11B100();
            break;
        case 2:
            func_0B3B38();
            break;
        case 4:
            func_0C1CA8();
            break;
        case 5:
            func_0AFF38();
            break;
        case 6:
            func_096550(2, 0);
            func_0B7DF0();
            break;
        case 7:
            func_0AE120();
            break;
        case 8:
            func_0AE9D0();
            break;
        case 9:
        case 18:
            func_0BE400();
            break;
        case 10:
            func_0B9D60();
            break;
        case 11:
            func_0C2DA8();
            break;
        case 21:
            func_0C3D38();
            break;
        case 22:
            func_0C42F0();
            break;
        case 24:
            func_0C4678();
            break;
        case 12:
            func_0AC140();
            break;
        case 20:
            func_0ACEF0();
            break;
        case 13:
            func_0B1C00();
            break;
        case 26:
            func_0B1D98();
            break;
        case 27:
            func_0B2528();
            break;
        case 56:
            func_0B3E18();
            break;
        case 34:
            func_0B8098();
            break;
        case 35:
            func_0B2A80();
            break;
        case 38:
            func_0B7798();
            break;
        case 37:
            func_0B81F0();
            break;
        case 28:
            func_0B1FF0();
            break;
        case 29:
            func_0BA6E8();
            break;
        case 30:
            func_0BAA50();
            break;
        case 31:
            func_0BB3C0();
            break;
        case 32:
            func_0BC9F0();
            break;
        case 33:
            func_0BD2C8();
            break;
        case 14:
            func_0C0458();
            break;
        case 15:
            func_0B30B8();
            break;
        case 19:
            func_0C4B80();
            break;
        case 16:
            func_0B1310();
            break;
        case 17:
            func_0AEF80();
            break;
        default:
            func_0A9518(0);
            break;
        }
    }
    func_09D748();
    if (func_0273E8(4)) {
        SetFlipped(1);
        D_001A5888 = 0;
        func_084A48(D_001A588C);
    }
    func_09D780();
    func_096738();
    func_08F3A0(0, 0xFFFFFFFF);
}
