/* RAC5 role
 * Symbol: func_0C1558
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0C34F0 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C1558; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C1558 */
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

extern Scene D_00343230;
extern unsigned char D_00215EC5, D_00215F4C, D_0020858D;
extern unsigned char D_0020F72C, D_0020F898;
extern int D_0020F89C;
extern float D_00215ECC, D_00215ED0;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01A8E8(int);
extern void func_0A5CB0(float, float);
extern void func_0A5D88(float, float);
extern void func_0A5CD0(void);
extern void func_000E08(unsigned int);
extern void func_001218(float);
extern void func_000E78(void);
extern void func_0B5288(void);
extern int func_13F230(int);
extern unsigned char func_000E58(int);
extern void func_001030(void);
extern void func_02A150(Matrix *, Matrix *);
extern unsigned int func_000FD0(void);
extern void func_09C0D8(Matrix *, float *, Matrix *, int);
extern void func_01AC90(int);
extern int func_029E98(unsigned int);
extern int func_0A5AE0(int);
extern void func_096FA0(int);
extern void func_0AE268(void);
extern void func_0AE0D0(int, float *);
extern void func_0D02C8(void);
extern void func_0CA140(void);
extern void func_0CB1F8(void);
extern void func_0D8E70(void);
extern void func_0C72C0(void);
extern void func_0CF290(void);
extern void func_0C54E0(void);
extern void func_0C5D88(void);
extern void func_0D55C8(void);
extern void func_0D0F20(void);
extern void func_0D9F80(void);
extern void func_0DAF10(void);
extern void func_0DB4C8(void);
extern void func_0DB850(void);
extern void func_0C34F0(void);
extern void func_0C42A0(void);
extern void func_0C8F88(void);
extern void func_0C9120(void);
extern void func_0C98B0(void);
extern void func_0CB9E8(void);
extern void func_0CF510(void);
extern void func_0C9E08(void);
extern void func_0CEB90(void);
extern void func_0CF668(void);
extern void func_0C9378(void);
extern void func_0D18A8(void);
extern void func_0D1C10(void);
extern void func_0D2580(void);
extern void func_0D3BB0(void);
extern void func_0D4488(void);
extern void func_0D7620(void);
extern void func_0CA3E8(void);
extern void func_0DBD58(void);
extern void func_0C8698(void);
extern void func_0C6308(void);
extern void func_0C0CD0(char *);
extern void func_0B5200(void);
extern void func_0B5238(void);
extern void func_0AE288(void);
extern void func_0A6340(int, unsigned int);

void func_0C1558(void)
{
    if (!D_00215EC5) {
        return;
    }
    if (D_00215F4C) {
        goto restore_aspect;
    }

    func_01A8E8(1);
    func_0A5CB0(1.0f, 1.0f);
    func_0A5D88(0.0f, 0.0f);
    func_0A5CD0();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000E08(0);
    func_001218(D_00215ECC);
    func_000E78();

    if (D_00343230.mode == 31) {
        func_0B5288();
    } else {
        int menu = func_13F230(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_0020858D && func_000E58(view)) {
                    func_000E08(view);
                    func_001030();
                    func_02A150(&first, &second);
                    func_09C0D8((Matrix *)func_000FD0(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_000E58(view)) {
                    func_000E08(view);
                    func_001030();
                    func_01AC90(view);
                }
            }
            func_0B5288();
        }
    }

    if (func_029E98(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A5AE0)(0);
        D_0020F72C = 0;
        D_0020F898 = 0;
        func_096FA0(D_0020F89C);
    }
    g_AspectRatioMult = 1.0f;
    func_000E08(0);
    func_001218(D_00215ED0);
    func_001030();
    func_0AE268();

    switch (D_00343230.mode) {
    case 1:
        func_0D02C8();
        break;
    case 3:
        func_0CA140();
        break;
    case 2:
        func_0CB1F8();
        break;
    case 4:
        func_0D8E70();
        break;
    case 5:
        func_0C72C0();
        break;
    case 6:
        func_0AE0D0(2, 0);
        func_0CF290();
        break;
    case 7:
        func_0C54E0();
        break;
    case 8:
        func_0C5D88();
        break;
    case 9:
    case 18:
        func_0D55C8();
        break;
    case 10:
        func_0D0F20();
        break;
    case 11:
        func_0D9F80();
        break;
    case 21:
        func_0DAF10();
        break;
    case 22:
        func_0DB4C8();
        break;
    case 24:
        func_0DB850();
        break;
    case 12:
        func_0C34F0();
        break;
    case 20:
        func_0C42A0();
        break;
    case 13:
        func_0C8F88();
        break;
    case 26:
        func_0C9120();
        break;
    case 27:
        func_0C98B0();
        break;
    case 56:
        func_0CB9E8();
        break;
    case 34:
        func_0CF510();
        break;
    case 35:
        func_0C9E08();
        break;
    case 38:
        func_0CEB90();
        break;
    case 37:
        func_0CF668();
        break;
    case 28:
        func_0C9378();
        break;
    case 29:
        func_0D18A8();
        break;
    case 30:
        func_0D1C10();
        break;
    case 31:
        func_0D2580();
        break;
    case 32:
        func_0D3BB0();
        break;
    case 33:
        func_0D4488();
        break;
    case 14:
        func_0D7620();
        break;
    case 15:
        func_0CA3E8();
        break;
    case 19:
        func_0DBD58();
        break;
    case 16:
        func_0C8698();
        break;
    case 17:
        func_0C6308();
        break;
    default:
        func_0C0CD0(0);
        break;
    }

    func_0B5200();
    if (func_029E98(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A5AE0)(1);
        D_0020F898 = 0;
        func_096FA0(D_0020F89C);
    }
    func_0B5238();
    func_0AE288();
    func_0A6340(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
