/* RAC5 role
 * Symbol: func_0C2658
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0C45E8 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C2658; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C2658 */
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

extern Scene D_0033FF30;
extern unsigned char D_002119C5, D_00211A4C, D_0020408D;
extern unsigned char D_0020B22C, D_0020B398;
extern int D_0020B39C;
extern float D_002119CC, D_002119D0;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01B5C8(int);
extern void func_0A73B0(float, float);
extern void func_0A7488(float, float);
extern void func_0A73D0(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0B6948(void);
extern int func_139160(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_02AE70(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_09F6A0(Matrix *, float *, Matrix *, int);
extern void func_01B970(int);
extern int func_02ABB8(unsigned int);
extern int func_0A71E0(int);
extern void func_09A578(int);
extern void func_0AF928(void);
extern void func_0AF790(int, float *);
extern void func_0D13C0(void);
extern void func_0CB238(void);
extern void func_0CC2F0(void);
extern void func_0D9F68(void);
extern void func_0C83B8(void);
extern void func_0D0388(void);
extern void func_0C65D8(void);
extern void func_0C6E80(void);
extern void func_0D66C0(void);
extern void func_0D2018(void);
extern void func_0DB068(void);
extern void func_0DBFF8(void);
extern void func_0DC5B0(void);
extern void func_0DC938(void);
extern void func_0C45E8(void);
extern void func_0C5398(void);
extern void func_0CA080(void);
extern void func_0CA218(void);
extern void func_0CA9A8(void);
extern void func_0CCAE0(void);
extern void func_0D0608(void);
extern void func_0CAF00(void);
extern void func_0CFC88(void);
extern void func_0D0760(void);
extern void func_0CA470(void);
extern void func_0D29A0(void);
extern void func_0D2D08(void);
extern void func_0D3678(void);
extern void func_0D4CA8(void);
extern void func_0D5580(void);
extern void func_0D8718(void);
extern void func_0CB4E0(void);
extern void func_0DCE40(void);
extern void func_0C9790(void);
extern void func_0C7400(void);
extern void func_0C1E00(char *);
extern void func_0B68C0(void);
extern void func_0B68F8(void);
extern void func_0AF948(void);
extern void func_0A7A40(int, unsigned int);

void func_0C2658(void)
{
    if (!D_002119C5) {
        return;
    }
    if (D_00211A4C) {
        goto restore_aspect;
    }

    func_01B5C8(1);
    func_0A73B0(1.0f, 1.0f);
    func_0A7488(0.0f, 0.0f);
    func_0A73D0();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_002119CC);
    func_001070();

    if (D_0033FF30.mode == 31) {
        func_0B6948();
    } else {
        int menu = func_139160(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_0020408D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_02AE70(&first, &second);
                    func_09F6A0((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01B970(view);
                }
            }
            func_0B6948();
        }
    }

    if (func_02ABB8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A71E0)(0);
        D_0020B22C = 0;
        D_0020B398 = 0;
        func_09A578(D_0020B39C);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_002119D0);
    func_001228();
    func_0AF928();

    switch (D_0033FF30.mode) {
    case 1:
        func_0D13C0();
        break;
    case 3:
        func_0CB238();
        break;
    case 2:
        func_0CC2F0();
        break;
    case 4:
        func_0D9F68();
        break;
    case 5:
        func_0C83B8();
        break;
    case 6:
        func_0AF790(2, 0);
        func_0D0388();
        break;
    case 7:
        func_0C65D8();
        break;
    case 8:
        func_0C6E80();
        break;
    case 9:
    case 18:
        func_0D66C0();
        break;
    case 10:
        func_0D2018();
        break;
    case 11:
        func_0DB068();
        break;
    case 21:
        func_0DBFF8();
        break;
    case 22:
        func_0DC5B0();
        break;
    case 24:
        func_0DC938();
        break;
    case 12:
        func_0C45E8();
        break;
    case 20:
        func_0C5398();
        break;
    case 13:
        func_0CA080();
        break;
    case 26:
        func_0CA218();
        break;
    case 27:
        func_0CA9A8();
        break;
    case 56:
        func_0CCAE0();
        break;
    case 34:
        func_0D0608();
        break;
    case 35:
        func_0CAF00();
        break;
    case 38:
        func_0CFC88();
        break;
    case 37:
        func_0D0760();
        break;
    case 28:
        func_0CA470();
        break;
    case 29:
        func_0D29A0();
        break;
    case 30:
        func_0D2D08();
        break;
    case 31:
        func_0D3678();
        break;
    case 32:
        func_0D4CA8();
        break;
    case 33:
        func_0D5580();
        break;
    case 14:
        func_0D8718();
        break;
    case 15:
        func_0CB4E0();
        break;
    case 19:
        func_0DCE40();
        break;
    case 16:
        func_0C9790();
        break;
    case 17:
        func_0C7400();
        break;
    default:
        func_0C1E00(0);
        break;
    }

    func_0B68C0();
    if (func_02ABB8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A71E0)(1);
        D_0020B398 = 0;
        func_09A578(D_0020B39C);
    }
    func_0B68F8();
    func_0AF948();
    func_0A7A40(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
