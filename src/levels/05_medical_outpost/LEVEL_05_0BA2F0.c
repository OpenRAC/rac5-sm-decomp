/* RAC5 role
 * Symbol: func_0BA2F0
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BC280 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BA2F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BA2F0 */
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

extern Scene D_003148F0;
extern unsigned char D_001EBD85, D_001EBE0C, D_001DE78D;
extern unsigned char D_001E55EC, D_001E5758;
extern int D_001E575C;
extern float D_001EBD8C, D_001EBD90;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01A200(int);
extern void func_09F058(float, float);
extern void func_09F130(float, float);
extern void func_09F078(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0AE5F8(void);
extern int func_12E728(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_029320(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_096630(Matrix *, float *, Matrix *, int);
extern void func_01A5A8(int);
extern int func_029068(unsigned int);
extern int func_09EE80(int);
extern void func_0915A0(int);
extern void func_0A75D8(void);
extern void func_0A7440(int, float *);
extern void func_0C8FD8(void);
extern void func_0C2ED0(void);
extern void func_0C3F88(void);
extern void func_0D1B80(void);
extern void func_0C0050(void);
extern void func_0C8020(void);
extern void func_0BE270(void);
extern void func_0BEB18(void);
extern void func_0CE2D8(void);
extern void func_0C9C30(void);
extern void func_0D2C80(void);
extern void func_0D3C10(void);
extern void func_0D41C8(void);
extern void func_0D4550(void);
extern void func_0BC280(void);
extern void func_0BD030(void);
extern void func_0C1D18(void);
extern void func_0C1EB0(void);
extern void func_0C2640(void);
extern void func_0C4778(void);
extern void func_0C82A0(void);
extern void func_0C2B98(void);
extern void func_0C7920(void);
extern void func_0C83F8(void);
extern void func_0C2108(void);
extern void func_0CA5B8(void);
extern void func_0CA920(void);
extern void func_0CB290(void);
extern void func_0CC8C0(void);
extern void func_0CD198(void);
extern void func_0D0330(void);
extern void func_0C3178(void);
extern void func_0D4A58(void);
extern void func_0C1428(void);
extern void func_0BF098(void);
extern void func_0B9A98(char *);
extern void func_0AE570(void);
extern void func_0AE5A8(void);
extern void func_0A75F8(void);
extern void func_09F6F0(int, unsigned int);

void func_0BA2F0(void)
{
    if (!D_001EBD85) {
        return;
    }
    if (D_001EBE0C) {
        goto restore_aspect;
    }

    func_01A200(1);
    func_09F058(1.0f, 1.0f);
    func_09F130(0.0f, 0.0f);
    func_09F078();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_001EBD8C);
    func_001070();

    if (D_003148F0.mode == 31) {
        func_0AE5F8();
    } else {
        int menu = func_12E728(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001DE78D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_029320(&first, &second);
                    func_096630((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01A5A8(view);
                }
            }
            func_0AE5F8();
        }
    }

    if (func_029068(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_09EE80)(0);
        D_001E55EC = 0;
        D_001E5758 = 0;
        func_0915A0(D_001E575C);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_001EBD90);
    func_001228();
    func_0A75D8();

    switch (D_003148F0.mode) {
    case 1:
        func_0C8FD8();
        break;
    case 3:
        func_0C2ED0();
        break;
    case 2:
        func_0C3F88();
        break;
    case 4:
        func_0D1B80();
        break;
    case 5:
        func_0C0050();
        break;
    case 6:
        func_0A7440(2, 0);
        func_0C8020();
        break;
    case 7:
        func_0BE270();
        break;
    case 8:
        func_0BEB18();
        break;
    case 9:
    case 18:
        func_0CE2D8();
        break;
    case 10:
        func_0C9C30();
        break;
    case 11:
        func_0D2C80();
        break;
    case 21:
        func_0D3C10();
        break;
    case 22:
        func_0D41C8();
        break;
    case 24:
        func_0D4550();
        break;
    case 12:
        func_0BC280();
        break;
    case 20:
        func_0BD030();
        break;
    case 13:
        func_0C1D18();
        break;
    case 26:
        func_0C1EB0();
        break;
    case 27:
        func_0C2640();
        break;
    case 56:
        func_0C4778();
        break;
    case 34:
        func_0C82A0();
        break;
    case 35:
        func_0C2B98();
        break;
    case 38:
        func_0C7920();
        break;
    case 37:
        func_0C83F8();
        break;
    case 28:
        func_0C2108();
        break;
    case 29:
        func_0CA5B8();
        break;
    case 30:
        func_0CA920();
        break;
    case 31:
        func_0CB290();
        break;
    case 32:
        func_0CC8C0();
        break;
    case 33:
        func_0CD198();
        break;
    case 14:
        func_0D0330();
        break;
    case 15:
        func_0C3178();
        break;
    case 19:
        func_0D4A58();
        break;
    case 16:
        func_0C1428();
        break;
    case 17:
        func_0BF098();
        break;
    default:
        func_0B9A98(0);
        break;
    }

    func_0AE570();
    if (func_029068(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_09EE80)(1);
        D_001E5758 = 0;
        func_0915A0(D_001E575C);
    }
    func_0AE5A8();
    func_0A75F8();
    func_09F6F0(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
