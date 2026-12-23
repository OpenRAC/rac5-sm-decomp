/* RAC5 role
 * Symbol: func_0AA770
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
 * Evidence: D_00276AF0 holds the number of the open screen, D_001BBB64 is a
 *   table of 20-byte records with a draw function, and the many func_0B and
 *   func_0C callees are the draw functions of single screens. func_093DC0
 *   fills 64 pixel wide columns of the mask and SetMirroring switches the
 *   mirrored display. The meaning of the modes 6, 11 and 12 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AA770; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AA770 */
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
extern unsigned char D_0019C015;
extern unsigned char D_001A541C;
extern unsigned char D_001A5588;
extern int D_001A558C;
extern unsigned char D_001ABC05;
extern float D_001ABC0C;
extern float D_001ABC10;
extern unsigned char D_001ABC8C;
extern ScreenHandler D_001BBB64[];
extern ScreenState D_00276AF0;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int s, int t);
extern void SetMirroring__Q34scee3Psp3Gumb(int enabled);
extern void func_000880(float *position, float *size, int full);
extern void func_000BF0(unsigned int camera);
extern unsigned char func_000CB8(int camera);
extern void func_000CD8(void);
extern unsigned int func_000DC0(void);
extern void func_000E20(void);
extern void func_001008(float fov);
extern void func_018D38(int pass);
extern void func_019138(unsigned int camera);
extern int func_0279E0(unsigned int bit);
extern void func_027C98(Matrix *projection, Matrix *view);
extern void func_070EB8(int run);
extern void func_0855B0(int state);
extern void func_08A000(unsigned int display, Matrix *projection, Matrix *view, int camera);
extern int func_08F420(int flag);
extern void func_08F5F8(float u, float v);
extern void func_08F618(void);
extern void func_08F6D0(float u, float v);
extern void func_08FC20(int a, unsigned int b);
extern void func_090AE0(int enable, unsigned char reference, unsigned int mode);
extern void func_090C00(int enable, unsigned int mode);
extern void func_090F58(int enable);
extern void func_093DC0(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_096DD0(unsigned int mode, float *offset);
extern void func_096F98(void);
extern void func_096FB8(void);
extern void func_09DFC8(void);
extern void func_09E000(void);
extern void func_09E050(void);
extern void func_0A9E18(char *text);
extern int func_1102C8(int port);
extern void func_0ACA40(void);
extern void func_0AD7F0(void);
extern void func_0AEA20(void);
extern void func_0AF2D0(void);
extern void func_0AF880(void);
extern void func_0B0838(void);
extern void func_0B1C10(void);
extern void func_0B2500(void);
extern void func_0B2698(void);
extern void func_0B28F0(void);
extern void func_0B2E28(void);
extern void func_0B3380(void);
extern void func_0B39B8(void);
extern void func_0B4438(void);
extern void func_0B4718(void);
extern void func_0B8098(void);
extern void func_0B86F0(void);
extern void func_0B8998(void);
extern void func_0B8AF0(void);
extern void func_0B9898(void);
extern void func_0BA660(void);
extern void func_0BAFE8(void);
extern void func_0BB350(void);
extern void func_0BBCC0(void);
extern void func_0BD2F0(void);
extern void func_0BDBC8(void);
extern void func_0BED00(void);
extern void func_0C0D58(void);
extern void func_0C25A8(void);
extern void func_0C36A8(void);
extern void func_0C4638(void);
extern void func_0C4BF0(void);
extern void func_0C4F78(void);
extern void func_0C5480(void);
extern void func_11CA80(void);
}

static inline void SetFlipped(int flag)
{
    SetMirroring__Q34scee3Psp3Gumb(flag);
    ((void (*)(int))func_08F420)(flag);
}

extern "C" void func_0AA770(void)
{
    int mode;
    unsigned int i;
    unsigned int j;

    if (!D_001ABC05)
        return;
    if (D_001ABC8C)
        return;
    func_018D38(1);
    func_08F5F8(1.0f, 1.0f);
    func_08F6D0(0.0f, 0.0f);
    func_08F618();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000BF0(0);
    func_001008(D_001ABC0C);
    func_000CD8();
    if (D_00276AF0.screen == 31) {
        func_09E050();
    } else {
        mode = func_1102C8(0);
        if (mode != 11 && mode != 6 && mode != 12) {
            for (i = 0; i < 2; i++) {
                if (D_0019C015 && func_000CB8(i)) {
                    Matrix projection;
                    Matrix view;

                    func_000BF0(i);
                    func_000E20();
                    func_027C98(&projection, &view);
                    func_08A000(func_000DC0(), &projection, &view, i);
                }
            }
            for (j = 0; j < 2; j++) {
                if (func_000CB8(j)) {
                    func_000BF0(j);
                    func_000E20();
                    func_070EB8(0);
                    if (func_000CB8(1)) {
                        func_090AE0(0, 64, 5);
                        func_090F58(1);
                        func_090C00(1, 1);
                        if (j == 0) {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093DC0(column * 64, position[1], 64, size[1], 0x40FF00FF, 0xFFFFFF);
                        } else {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093DC0(column * 64, position[1], 64, size[1], 0x8F00, 0);
                            func_000880(position, size, 0);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_093DC0(column * 64, position[1], 64, size[1], 0xFF0000, 0xFFFFFF);
                        }
                        func_090C00(1, 2);
                    }
                    func_019138(j);
                }
            }
            func_09E050();
        }
    }
    if (func_0279E0(4)) {
        SetFlipped(0);
        D_001A541C = 0;
        D_001A5588 = 0;
        func_0855B0(D_001A558C);
    }
    func_000BF0(0);
    func_001008(D_001ABC10);
    func_000E20();
    func_096F98();
    if ((unsigned int)(D_00276AF0.screen - 39) < 15) {
        D_001BBB64[D_00276AF0.screen].draw();
    } else {
        func_096DD0(2, 0);
        switch (D_00276AF0.screen) {
        case 1:
            func_0B9898();
            break;
        case 3:
            func_096DD0(2, 0);
            /* fall through */
        case 36:
            func_11CA80();
            break;
        case 2:
            func_0B4438();
            break;
        case 4:
            func_0C25A8();
            break;
        case 5:
            func_0B0838();
            break;
        case 6:
            func_096DD0(2, 0);
            func_0B86F0();
            break;
        case 7:
            func_0AEA20();
            break;
        case 8:
            func_0AF2D0();
            break;
        case 9:
        case 18:
            func_0BED00();
            break;
        case 10:
            func_0BA660();
            break;
        case 11:
            func_0C36A8();
            break;
        case 21:
            func_0C4638();
            break;
        case 22:
            func_0C4BF0();
            break;
        case 24:
            func_0C4F78();
            break;
        case 12:
            func_0ACA40();
            break;
        case 20:
            func_0AD7F0();
            break;
        case 13:
            func_0B2500();
            break;
        case 26:
            func_0B2698();
            break;
        case 27:
            func_0B2E28();
            break;
        case 56:
            func_0B4718();
            break;
        case 34:
            func_0B8998();
            break;
        case 35:
            func_0B3380();
            break;
        case 38:
            func_0B8098();
            break;
        case 37:
            func_0B8AF0();
            break;
        case 28:
            func_0B28F0();
            break;
        case 29:
            func_0BAFE8();
            break;
        case 30:
            func_0BB350();
            break;
        case 31:
            func_0BBCC0();
            break;
        case 32:
            func_0BD2F0();
            break;
        case 33:
            func_0BDBC8();
            break;
        case 14:
            func_0C0D58();
            break;
        case 15:
            func_0B39B8();
            break;
        case 19:
            func_0C5480();
            break;
        case 16:
            func_0B1C10();
            break;
        case 17:
            func_0AF880();
            break;
        default:
            func_0A9E18(0);
            break;
        }
    }
    func_09DFC8();
    if (func_0279E0(4)) {
        SetFlipped(1);
        D_001A5588 = 0;
        func_0855B0(D_001A558C);
    }
    func_09E000();
    func_096FB8();
    func_08FC20(0, 0xFFFFFFFF);
}
