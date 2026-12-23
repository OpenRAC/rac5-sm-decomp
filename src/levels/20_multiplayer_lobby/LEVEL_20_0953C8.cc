/* RAC5 role
 * Symbol: func_0953C8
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
 * Evidence: D_0019A1B0 holds the number of the open screen, D_0011D08C is a
 *   table of 20-byte records with a draw function, and the many func_0B and
 *   func_0C callees are the draw functions of single screens. func_07EC28
 *   fills 64 pixel wide columns of the mask and SetMirroring switches the
 *   mirrored display. The meaning of the modes 6, 11 and 12 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0953C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0953C8 */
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
extern unsigned char D_000FD57D;
extern unsigned char D_0010697C;
extern unsigned char D_00106AE8;
extern int D_00106AEC;
extern unsigned char D_0010D165;
extern float D_0010D16C;
extern float D_0010D170;
extern unsigned char D_0010D1EC;
extern ScreenHandler D_0011D08C[];
extern ScreenState D_0019A1B0;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int s, int t);
extern void SetMirroring__Q34scee3Psp3Gumb(int enabled);
extern void func_000868(float *position, float *size, int full);
extern void func_000BD8(unsigned int camera);
extern unsigned char func_000C78(int camera);
extern void func_000C98(void);
extern unsigned int func_000D80(void);
extern void func_000DE0(void);
extern void func_000FC8(float fov);
extern void func_016DF0(int pass);
extern void func_0171F0(unsigned int camera);
extern int func_024940(unsigned int bit);
extern void func_024BF8(Matrix *projection, Matrix *view);
extern void func_05FD60(int run);
extern void func_072938(int state);
extern void func_0772F0(unsigned int display, Matrix *projection, Matrix *view, int camera);
extern int func_07A288(int flag);
extern void func_07A460(float u, float v);
extern void func_07A480(void);
extern void func_07A538(float u, float v);
extern void func_07AA88(int a, unsigned int b);
extern void func_07B948(int enable, unsigned char reference, unsigned int mode);
extern void func_07BA68(int enable, unsigned int mode);
extern void func_07BDC0(int enable);
extern void func_07EC28(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_081C38(unsigned int mode, float *offset);
extern void func_081E00(void);
extern void func_081E20(void);
extern void func_088E30(void);
extern void func_088E68(void);
extern void func_088EB8(void);
extern void func_094A70(char *text);
extern int func_0E2A10(int port);
extern void func_097698(void);
extern void func_098448(void);
extern void func_099678(void);
extern void func_099F28(void);
extern void func_09A4D8(void);
extern void func_09B490(void);
extern void func_09C868(void);
extern void func_09D158(void);
extern void func_09D2F0(void);
extern void func_09D548(void);
extern void func_09DA80(void);
extern void func_09DFD8(void);
extern void func_09E610(void);
extern void func_09F090(void);
extern void func_09F370(void);
extern void func_0A2CF0(void);
extern void func_0A3348(void);
extern void func_0A35F0(void);
extern void func_0A3748(void);
extern void func_0A44F0(void);
extern void func_0A52B8(void);
extern void func_0A5C40(void);
extern void func_0A5FA8(void);
extern void func_0A6918(void);
extern void func_0A7F48(void);
extern void func_0A8820(void);
extern void func_0A9958(void);
extern void func_0AB9B0(void);
extern void func_0AD200(void);
extern void func_0AE300(void);
extern void func_0AF290(void);
extern void func_0AF848(void);
extern void func_0AFBD0(void);
extern void func_0B00D8(void);
extern void func_0EE4B8(void);
}

static inline void SetFlipped(int flag)
{
    SetMirroring__Q34scee3Psp3Gumb(flag);
    ((void (*)(int))func_07A288)(flag);
}

extern "C" void func_0953C8(void)
{
    int mode;
    unsigned int i;
    unsigned int j;

    if (!D_0010D165)
        return;
    if (D_0010D1EC)
        return;
    func_016DF0(1);
    func_07A460(1.0f, 1.0f);
    func_07A538(0.0f, 0.0f);
    func_07A480();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000BD8(0);
    func_000FC8(D_0010D16C);
    func_000C98();
    if (D_0019A1B0.screen == 31) {
        func_088EB8();
    } else {
        mode = func_0E2A10(0);
        if (mode != 11 && mode != 6 && mode != 12) {
            for (i = 0; i < 2; i++) {
                if (D_000FD57D && func_000C78(i)) {
                    Matrix projection;
                    Matrix view;

                    func_000BD8(i);
                    func_000DE0();
                    func_024BF8(&projection, &view);
                    func_0772F0(func_000D80(), &projection, &view, i);
                }
            }
            for (j = 0; j < 2; j++) {
                if (func_000C78(j)) {
                    func_000BD8(j);
                    func_000DE0();
                    func_05FD60(0);
                    if (func_000C78(1)) {
                        func_07B948(0, 64, 5);
                        func_07BDC0(1);
                        func_07BA68(1, 1);
                        if (j == 0) {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000868(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_07EC28(column * 64, position[1], 64, size[1], 0x40FF00FF, 0xFFFFFF);
                        } else {
                            float position[4];
                            float size[4];
                            unsigned int column;

                            func_000868(position, size, 1);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_07EC28(column * 64, position[1], 64, size[1], 0x8F00, 0);
                            func_000868(position, size, 0);
                            for (column = 0; column < size[0] / 64.0f; column++)
                                func_07EC28(column * 64, position[1], 64, size[1], 0xFF0000, 0xFFFFFF);
                        }
                        func_07BA68(1, 2);
                    }
                    func_0171F0(j);
                }
            }
            func_088EB8();
        }
    }
    if (func_024940(4)) {
        SetFlipped(0);
        D_0010697C = 0;
        D_00106AE8 = 0;
        func_072938(D_00106AEC);
    }
    func_000BD8(0);
    func_000FC8(D_0010D170);
    func_000DE0();
    func_081E00();
    if ((unsigned int)(D_0019A1B0.screen - 39) < 15) {
        D_0011D08C[D_0019A1B0.screen].draw();
    } else {
        func_081C38(2, 0);
        switch (D_0019A1B0.screen) {
        case 1:
            func_0A44F0();
            break;
        case 3:
            func_081C38(2, 0);
            /* fall through */
        case 36:
            func_0EE4B8();
            break;
        case 2:
            func_09F090();
            break;
        case 4:
            func_0AD200();
            break;
        case 5:
            func_09B490();
            break;
        case 6:
            func_081C38(2, 0);
            func_0A3348();
            break;
        case 7:
            func_099678();
            break;
        case 8:
            func_099F28();
            break;
        case 9:
        case 18:
            func_0A9958();
            break;
        case 10:
            func_0A52B8();
            break;
        case 11:
            func_0AE300();
            break;
        case 21:
            func_0AF290();
            break;
        case 22:
            func_0AF848();
            break;
        case 24:
            func_0AFBD0();
            break;
        case 12:
            func_097698();
            break;
        case 20:
            func_098448();
            break;
        case 13:
            func_09D158();
            break;
        case 26:
            func_09D2F0();
            break;
        case 27:
            func_09DA80();
            break;
        case 56:
            func_09F370();
            break;
        case 34:
            func_0A35F0();
            break;
        case 35:
            func_09DFD8();
            break;
        case 38:
            func_0A2CF0();
            break;
        case 37:
            func_0A3748();
            break;
        case 28:
            func_09D548();
            break;
        case 29:
            func_0A5C40();
            break;
        case 30:
            func_0A5FA8();
            break;
        case 31:
            func_0A6918();
            break;
        case 32:
            func_0A7F48();
            break;
        case 33:
            func_0A8820();
            break;
        case 14:
            func_0AB9B0();
            break;
        case 15:
            func_09E610();
            break;
        case 19:
            func_0B00D8();
            break;
        case 16:
            func_09C868();
            break;
        case 17:
            func_09A4D8();
            break;
        default:
            func_094A70(0);
            break;
        }
    }
    func_088E30();
    if (func_024940(4)) {
        SetFlipped(1);
        D_00106AE8 = 0;
        func_072938(D_00106AEC);
    }
    func_088E68();
    func_081E20();
    func_07AA88(0, 0xFFFFFFFF);
}
