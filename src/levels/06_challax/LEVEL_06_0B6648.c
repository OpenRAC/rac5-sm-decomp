/* RAC5 role
 * Symbol: func_0B6648
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0B85D8 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B6648; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B6648 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    unsigned char pad00[0x54];
    void *list;
} DisplayLists;

extern Scene D_003157B0;
extern unsigned char D_001EB905, D_001EB98C, D_001DE30D;
extern unsigned char D_001E516C, D_001E52D8;
extern int D_001E52DC;
extern float D_001EB90C, D_001EB910;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_019468(int);
extern void func_09B270(float, float);
extern void func_09B348(float, float);
extern void func_09B290(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0AA808(void);
extern int func_129480(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_028A90(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_091CE0(Matrix *, float *, Matrix *, int);
extern void func_019810(int);
extern int func_0287D8(unsigned int);
extern int func_09B0A0(int);
extern void func_08CAF8(int);
extern void func_0A37E8(void);
extern void func_0A3650(int, float *);
extern void func_0C5330(void);
extern void func_0BF228(void);
extern void func_0C02E0(void);
extern void func_0CDED8(void);
extern void func_0BC3A8(void);
extern void func_0C4378(void);
extern void func_0BA5C8(void);
extern void func_0BAE70(void);
extern void func_0CA630(void);
extern void func_0C5F88(void);
extern void func_0CEFD8(void);
extern void func_0CFF68(void);
extern void func_0D0520(void);
extern void func_0D08A8(void);
extern void func_0B85D8(void);
extern void func_0B9388(void);
extern void func_0BE070(void);
extern void func_0BE208(void);
extern void func_0BE998(void);
extern void func_0C0AD0(void);
extern void func_0C45F8(void);
extern void func_0BEEF0(void);
extern void func_0C3C78(void);
extern void func_0C4750(void);
extern void func_0BE460(void);
extern void func_0C6910(void);
extern void func_0C6C78(void);
extern void func_0C75E8(void);
extern void func_0C8C18(void);
extern void func_0C94F0(void);
extern void func_0CC688(void);
extern void func_0BF4D0(void);
extern void func_0D0DB0(void);
extern void func_0BD780(void);
extern void func_0BB3F0(void);
extern void func_0B5DF0(char *);
extern void func_0AA780(void);
extern void func_0AA7B8(void);
extern void func_0A3808(void);
extern void func_09B900(int, unsigned int);

void func_0B6648(void)
{
    if (!D_001EB905) {
        return;
    }
    if (D_001EB98C) {
        goto restore_aspect;
    }

    func_019468(1);
    func_09B270(1.0f, 1.0f);
    func_09B348(0.0f, 0.0f);
    func_09B290();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_001EB90C);
    func_001070();

    if (D_003157B0.mode == 31) {
        func_0AA808();
    } else {
        int menu = func_129480(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001DE30D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_028A90(&first, &second);
                    func_091CE0((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_019810(view);
                }
            }
            func_0AA808();
        }
    }

    if (func_0287D8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_09B0A0)(0);
        D_001E516C = 0;
        D_001E52D8 = 0;
        func_08CAF8(D_001E52DC);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_001EB910);
    func_001228();
    func_0A37E8();

    switch (D_003157B0.mode) {
    case 1:
        func_0C5330();
        break;
    case 3:
        func_0BF228();
        break;
    case 2:
        func_0C02E0();
        break;
    case 4:
        func_0CDED8();
        break;
    case 5:
        func_0BC3A8();
        break;
    case 6:
        func_0A3650(2, 0);
        func_0C4378();
        break;
    case 7:
        func_0BA5C8();
        break;
    case 8:
        func_0BAE70();
        break;
    case 9:
    case 18:
        func_0CA630();
        break;
    case 10:
        func_0C5F88();
        break;
    case 11:
        func_0CEFD8();
        break;
    case 21:
        func_0CFF68();
        break;
    case 22:
        func_0D0520();
        break;
    case 24:
        func_0D08A8();
        break;
    case 12:
        func_0B85D8();
        break;
    case 20:
        func_0B9388();
        break;
    case 13:
        func_0BE070();
        break;
    case 26:
        func_0BE208();
        break;
    case 27:
        func_0BE998();
        break;
    case 56:
        func_0C0AD0();
        break;
    case 34:
        func_0C45F8();
        break;
    case 35:
        func_0BEEF0();
        break;
    case 38:
        func_0C3C78();
        break;
    case 37:
        func_0C4750();
        break;
    case 28:
        func_0BE460();
        break;
    case 29:
        func_0C6910();
        break;
    case 30:
        func_0C6C78();
        break;
    case 31:
        func_0C75E8();
        break;
    case 32:
        func_0C8C18();
        break;
    case 33:
        func_0C94F0();
        break;
    case 14:
        func_0CC688();
        break;
    case 15:
        func_0BF4D0();
        break;
    case 19:
        func_0D0DB0();
        break;
    case 16:
        func_0BD780();
        break;
    case 17:
        func_0BB3F0();
        break;
    default:
        func_0B5DF0(0);
        break;
    }

    func_0AA780();
    if (func_0287D8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_09B0A0)(1);
        D_001E52D8 = 0;
        func_08CAF8(D_001E52DC);
    }
    func_0AA7B8();
    func_0A3808();
    func_09B900(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
