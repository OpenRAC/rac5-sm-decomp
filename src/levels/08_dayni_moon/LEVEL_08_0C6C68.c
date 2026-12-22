/* RAC5 role
 * Symbol: func_0C6C68
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0C8C00 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C6C68; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C6C68 */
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

extern Scene D_00377CB0;
extern unsigned char D_002458C5, D_0024594C, D_00237F8D;
extern unsigned char D_0023F12C, D_0023F298;
extern int D_0023F29C;
extern float D_002458CC, D_002458D0;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01B5E0(int);
extern void func_0AB398(float, float);
extern void func_0AB470(float, float);
extern void func_0AB3B8(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0BA970(void);
extern int func_1442E8(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_02AC20(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_0A1070(Matrix *, float *, Matrix *, int);
extern void func_01B988(int);
extern int func_02A968(unsigned int);
extern int func_0AB1C8(int);
extern void func_09BDC8(int);
extern void func_0B3950(void);
extern void func_0B37B8(int, float *);
extern void func_0D59D8(void);
extern void func_0CF850(void);
extern void func_0D0908(void);
extern void func_0DE580(void);
extern void func_0CC9D0(void);
extern void func_0D49A0(void);
extern void func_0CABF0(void);
extern void func_0CB498(void);
extern void func_0DACD8(void);
extern void func_0D6630(void);
extern void func_0DF690(void);
extern void func_0E0620(void);
extern void func_0E0BD8(void);
extern void func_0E0F60(void);
extern void func_0C8C00(void);
extern void func_0C99B0(void);
extern void func_0CE698(void);
extern void func_0CE830(void);
extern void func_0CEFC0(void);
extern void func_0D10F8(void);
extern void func_0D4C20(void);
extern void func_0CF518(void);
extern void func_0D42A0(void);
extern void func_0D4D78(void);
extern void func_0CEA88(void);
extern void func_0D6FB8(void);
extern void func_0D7320(void);
extern void func_0D7C90(void);
extern void func_0D92C0(void);
extern void func_0D9B98(void);
extern void func_0DCD30(void);
extern void func_0CFAF8(void);
extern void func_0E1468(void);
extern void func_0CDDA8(void);
extern void func_0CBA18(void);
extern void func_0C63E0(char *);
extern void func_0BA8E8(void);
extern void func_0BA920(void);
extern void func_0B3970(void);
extern void func_0ABA28(int, unsigned int);

void func_0C6C68(void)
{
    if (!D_002458C5) {
        return;
    }
    if (D_0024594C) {
        goto restore_aspect;
    }

    func_01B5E0(1);
    func_0AB398(1.0f, 1.0f);
    func_0AB470(0.0f, 0.0f);
    func_0AB3B8();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_002458CC);
    func_001070();

    if (D_00377CB0.mode == 31) {
        func_0BA970();
    } else {
        int menu = func_1442E8(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_00237F8D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_02AC20(&first, &second);
                    func_0A1070((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01B988(view);
                }
            }
            func_0BA970();
        }
    }

    if (func_02A968(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0AB1C8)(0);
        D_0023F12C = 0;
        D_0023F298 = 0;
        func_09BDC8(D_0023F29C);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_002458D0);
    func_001228();
    func_0B3950();

    switch (D_00377CB0.mode) {
    case 1:
        func_0D59D8();
        break;
    case 3:
        func_0CF850();
        break;
    case 2:
        func_0D0908();
        break;
    case 4:
        func_0DE580();
        break;
    case 5:
        func_0CC9D0();
        break;
    case 6:
        func_0B37B8(2, 0);
        func_0D49A0();
        break;
    case 7:
        func_0CABF0();
        break;
    case 8:
        func_0CB498();
        break;
    case 9:
    case 18:
        func_0DACD8();
        break;
    case 10:
        func_0D6630();
        break;
    case 11:
        func_0DF690();
        break;
    case 21:
        func_0E0620();
        break;
    case 22:
        func_0E0BD8();
        break;
    case 24:
        func_0E0F60();
        break;
    case 12:
        func_0C8C00();
        break;
    case 20:
        func_0C99B0();
        break;
    case 13:
        func_0CE698();
        break;
    case 26:
        func_0CE830();
        break;
    case 27:
        func_0CEFC0();
        break;
    case 56:
        func_0D10F8();
        break;
    case 34:
        func_0D4C20();
        break;
    case 35:
        func_0CF518();
        break;
    case 38:
        func_0D42A0();
        break;
    case 37:
        func_0D4D78();
        break;
    case 28:
        func_0CEA88();
        break;
    case 29:
        func_0D6FB8();
        break;
    case 30:
        func_0D7320();
        break;
    case 31:
        func_0D7C90();
        break;
    case 32:
        func_0D92C0();
        break;
    case 33:
        func_0D9B98();
        break;
    case 14:
        func_0DCD30();
        break;
    case 15:
        func_0CFAF8();
        break;
    case 19:
        func_0E1468();
        break;
    case 16:
        func_0CDDA8();
        break;
    case 17:
        func_0CBA18();
        break;
    default:
        func_0C63E0(0);
        break;
    }

    func_0BA8E8();
    if (func_02A968(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0AB1C8)(1);
        D_0023F298 = 0;
        func_09BDC8(D_0023F29C);
    }
    func_0BA920();
    func_0B3970();
    func_0ABA28(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
