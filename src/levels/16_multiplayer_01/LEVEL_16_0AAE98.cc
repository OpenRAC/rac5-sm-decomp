/* RAC5 role
 * Symbol: func_0AAE98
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
 * Evidence: D_00276970 holds the number of the open screen, D_001BA9EC is a
 *   table of 20-byte records with a draw function, and the many func_0B and
 *   func_0C callees are the draw functions of single screens. func_094530
 *   fills 64 pixel wide columns of the mask and SetMirroring switches the
 *   mirrored display. The meaning of the modes 6, 11 and 12 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AAE98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AAE98 */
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
extern unsigned char D_0019AE95;
extern unsigned char D_001A429C;
extern unsigned char D_001A4408;
extern int D_001A440C;
extern unsigned char D_001AAA85;
extern float D_001AAA8C;
extern float D_001AAA90;
extern unsigned char D_001AAB0C;
extern ScreenHandler D_001BA9EC[];
extern ScreenState D_00276970;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int s, int t);
extern void SetMirroring__Q34scee3Psp3Gumb(int enabled);
extern void func_000880(float *position, float *size, int full);
extern void func_000BF0(unsigned int camera);
extern unsigned char func_000CB8(int camera);
extern void func_000CD8(void);
extern unsigned int func_000DC0(void);
extern void func_000E20(void);
extern void func_001008(float fov);
extern void func_019038(int pass);
extern void func_019438(unsigned int camera);
extern int func_027E38(unsigned int bit);
extern void func_0280F0(Matrix *projection, Matrix *view);
extern void func_070D70(int run);
extern void func_085100(int state);
extern void func_089B50(unsigned int display, Matrix *projection, Matrix *view, int camera);
extern int func_08FB88(int flag);
extern void func_08FD68(float u, float v);
extern void func_08FD88(void);
extern void func_08FE40(float u, float v);
extern void func_090390(int a, unsigned int b);
extern void func_091250(int enable, unsigned char reference, unsigned int mode);
extern void func_091370(int enable, unsigned int mode);
extern void func_0916C8(int enable);
extern void func_094530(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_097540(unsigned int mode, float *offset);
extern void func_097708(void);
extern void func_097728(void);
extern void func_09E738(void);
extern void func_09E770(void);
extern void func_09E7C0(void);
extern void func_0AA540(char *text);
extern int func_10FC28(int port);
extern void func_0AD168(void);
extern void func_0ADF18(void);
extern void func_0AF148(void);
extern void func_0AF9F8(void);
extern void func_0AFFA8(void);
extern void func_0B0F60(void);
extern void func_0B2338(void);
extern void func_0B2C28(void);
extern void func_0B2DC0(void);
extern void func_0B3018(void);
extern void func_0B3550(void);
extern void func_0B3AA8(void);
extern void func_0B40E0(void);
extern void func_0B4B60(void);
extern void func_0B4E40(void);
extern void func_0B87C0(void);
extern void func_0B8E18(void);
extern void func_0B90C0(void);
extern void func_0B9218(void);
extern void func_0B9FC0(void);
extern void func_0BAD88(void);
extern void func_0BB710(void);
extern void func_0BBA78(void);
extern void func_0BC3E8(void);
extern void func_0BDA18(void);
extern void func_0BE2F0(void);
extern void func_0BF428(void);
extern void func_0C1480(void);
extern void func_0C2CD0(void);
extern void func_0C3DD0(void);
extern void func_0C4D60(void);
extern void func_0C5318(void);
extern void func_0C56A0(void);
extern void func_0C5BA8(void);
extern void func_11C110(void);
}

static inline void SetFlipped(int flag)
{
    SetMirroring__Q34scee3Psp3Gumb(flag);
    ((void (*)(int))func_08FB88)(flag);
}

extern "C" void func_0AAE98(void)
{
    int mode;
    unsigned int i;
    unsigned int j;

    if (!D_001AAA85)
        return;
    if (D_001AAB0C)
        return;
    func_019038(1);
    func_08FD68(1.0f, 1.0f);
    func_08FE40(0.0f, 0.0f);
    func_08FD88();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000BF0(0);
    func_001008(D_001AAA8C);
    func_000CD8();
    if (D_00276970.screen == 31) {
        func_09E7C0();
    } else {
        mode = func_10FC28(0);
        if (mode != 11 && mode != 6 && mode != 12) {
            for (i = 0; i < 2; i++) {
                if (D_0019AE95 && func_000CB8(i)) {
                    Matrix projection;
                    Matrix view;

                    func_000BF0(i);
                    func_000E20();
                    func_0280F0(&projection, &view);
                    func_089B50(func_000DC0(), &projection, &view, i);
                }
            }
            for (j = 0; j < 2; j++) {
                if (func_000CB8(j)) {
                    func_000BF0(j);
                    func_000E20();
                    func_070D70(0);
                    if (func_000CB8(1)) {
                        func_091250(0, 64, 5);
                        func_0916C8(1);
                        func_091370(1, 1);
                        if (j == 0) {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_094530(column * 64, position[1], 64, size[1], 0x40FF00FF, 0xFFFFFF);
                        } else {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000880(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_094530(column * 64, position[1], 64, size[1], 0x8F00, 0);
                            func_000880(position, size, 0);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_094530(column * 64, position[1], 64, size[1], 0xFF0000, 0xFFFFFF);
                        }
                        func_091370(1, 2);
                    }
                    func_019438(j);
                }
            }
            func_09E7C0();
        }
    }
    if (func_027E38(4)) {
        SetFlipped(0);
        D_001A429C = 0;
        D_001A4408 = 0;
        func_085100(D_001A440C);
    }
    func_000BF0(0);
    func_001008(D_001AAA90);
    func_000E20();
    func_097708();
    if ((unsigned int)(D_00276970.screen - 39) < 15) {
        D_001BA9EC[D_00276970.screen].draw();
    } else {
        func_097540(2, 0);
        switch (D_00276970.screen) {
        case 1:
            func_0B9FC0();
            break;
        case 3:
            func_097540(2, 0);
            /* fall through */
        case 36:
            func_11C110();
            break;
        case 2:
            func_0B4B60();
            break;
        case 4:
            func_0C2CD0();
            break;
        case 5:
            func_0B0F60();
            break;
        case 6:
            func_097540(2, 0);
            func_0B8E18();
            break;
        case 7:
            func_0AF148();
            break;
        case 8:
            func_0AF9F8();
            break;
        case 9:
        case 18:
            func_0BF428();
            break;
        case 10:
            func_0BAD88();
            break;
        case 11:
            func_0C3DD0();
            break;
        case 21:
            func_0C4D60();
            break;
        case 22:
            func_0C5318();
            break;
        case 24:
            func_0C56A0();
            break;
        case 12:
            func_0AD168();
            break;
        case 20:
            func_0ADF18();
            break;
        case 13:
            func_0B2C28();
            break;
        case 26:
            func_0B2DC0();
            break;
        case 27:
            func_0B3550();
            break;
        case 56:
            func_0B4E40();
            break;
        case 34:
            func_0B90C0();
            break;
        case 35:
            func_0B3AA8();
            break;
        case 38:
            func_0B87C0();
            break;
        case 37:
            func_0B9218();
            break;
        case 28:
            func_0B3018();
            break;
        case 29:
            func_0BB710();
            break;
        case 30:
            func_0BBA78();
            break;
        case 31:
            func_0BC3E8();
            break;
        case 32:
            func_0BDA18();
            break;
        case 33:
            func_0BE2F0();
            break;
        case 14:
            func_0C1480();
            break;
        case 15:
            func_0B40E0();
            break;
        case 19:
            func_0C5BA8();
            break;
        case 16:
            func_0B2338();
            break;
        case 17:
            func_0AFFA8();
            break;
        default:
            func_0AA540(0);
            break;
        }
    }
    func_09E738();
    if (func_027E38(4)) {
        SetFlipped(1);
        D_001A4408 = 0;
        func_085100(D_001A440C);
    }
    func_09E770();
    func_097728();
    func_090390(0, 0xFFFFFFFF);
}
