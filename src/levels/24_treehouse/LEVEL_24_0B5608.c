/* RAC5 role
 * Symbol: func_0B5608
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0B75A0 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B5608; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B5608 */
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

extern Scene D_002F48F0;
extern unsigned char D_001CD685, D_001CD70C, D_001C008D;
extern unsigned char D_001C6EEC, D_001C7058;
extern int D_001C705C;
extern float D_001CD68C, D_001CD690;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_019258(int);
extern void func_09A318(float, float);
extern void func_09A3F0(float, float);
extern void func_09A338(void);
extern void func_000E08(unsigned int);
extern void func_001218(float);
extern void func_000E78(void);
extern void func_0A98B0(void);
extern int func_1288B0(int);
extern unsigned char func_000E58(int);
extern void func_001030(void);
extern void func_027BE8(Matrix *, Matrix *);
extern unsigned int func_000FD0(void);
extern void func_091F28(Matrix *, float *, Matrix *, int);
extern void func_019600(int);
extern int func_027930(unsigned int);
extern int func_09A148(int);
extern void func_08CCA8(int);
extern void func_0A2890(void);
extern void func_0A26F8(int, float *);
extern void func_0C4378(void);
extern void func_0BE1F0(void);
extern void func_0BF2A8(void);
extern void func_0CCF18(void);
extern void func_0BB370(void);
extern void func_0C3340(void);
extern void func_0B9590(void);
extern void func_0B9E38(void);
extern void func_0C9670(void);
extern void func_0C4FD0(void);
extern void func_0CE028(void);
extern void func_0CEFB8(void);
extern void func_0CF570(void);
extern void func_0CF8F8(void);
extern void func_0B75A0(void);
extern void func_0B8350(void);
extern void func_0BD038(void);
extern void func_0BD1D0(void);
extern void func_0BD960(void);
extern void func_0BFA98(void);
extern void func_0C35C0(void);
extern void func_0BDEB8(void);
extern void func_0C2C40(void);
extern void func_0C3718(void);
extern void func_0BD428(void);
extern void func_0C5958(void);
extern void func_0C5CC0(void);
extern void func_0C6630(void);
extern void func_0C7C60(void);
extern void func_0C8538(void);
extern void func_0CB6C8(void);
extern void func_0BE498(void);
extern void func_0CFE00(void);
extern void func_0BC748(void);
extern void func_0BA3B8(void);
extern void func_0B4D80(char *);
extern void func_0A9828(void);
extern void func_0A9860(void);
extern void func_0A28B0(void);
extern void func_09A9A8(int, unsigned int);

void func_0B5608(void)
{
    if (!D_001CD685) {
        return;
    }
    if (D_001CD70C) {
        goto restore_aspect;
    }

    func_019258(1);
    func_09A318(1.0f, 1.0f);
    func_09A3F0(0.0f, 0.0f);
    func_09A338();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000E08(0);
    func_001218(D_001CD68C);
    func_000E78();

    if (D_002F48F0.mode == 31) {
        func_0A98B0();
    } else {
        int menu = func_1288B0(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001C008D && func_000E58(view)) {
                    func_000E08(view);
                    func_001030();
                    func_027BE8(&first, &second);
                    func_091F28((Matrix *)func_000FD0(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_000E58(view)) {
                    func_000E08(view);
                    func_001030();
                    func_019600(view);
                }
            }
            func_0A98B0();
        }
    }

    if (func_027930(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_09A148)(0);
        D_001C6EEC = 0;
        D_001C7058 = 0;
        func_08CCA8(D_001C705C);
    }
    g_AspectRatioMult = 1.0f;
    func_000E08(0);
    func_001218(D_001CD690);
    func_001030();
    func_0A2890();

    switch (D_002F48F0.mode) {
    case 1:
        func_0C4378();
        break;
    case 3:
        func_0BE1F0();
        break;
    case 2:
        func_0BF2A8();
        break;
    case 4:
        func_0CCF18();
        break;
    case 5:
        func_0BB370();
        break;
    case 6:
        func_0A26F8(2, 0);
        func_0C3340();
        break;
    case 7:
        func_0B9590();
        break;
    case 8:
        func_0B9E38();
        break;
    case 9:
    case 18:
        func_0C9670();
        break;
    case 10:
        func_0C4FD0();
        break;
    case 11:
        func_0CE028();
        break;
    case 21:
        func_0CEFB8();
        break;
    case 22:
        func_0CF570();
        break;
    case 24:
        func_0CF8F8();
        break;
    case 12:
        func_0B75A0();
        break;
    case 20:
        func_0B8350();
        break;
    case 13:
        func_0BD038();
        break;
    case 26:
        func_0BD1D0();
        break;
    case 27:
        func_0BD960();
        break;
    case 56:
        func_0BFA98();
        break;
    case 34:
        func_0C35C0();
        break;
    case 35:
        func_0BDEB8();
        break;
    case 38:
        func_0C2C40();
        break;
    case 37:
        func_0C3718();
        break;
    case 28:
        func_0BD428();
        break;
    case 29:
        func_0C5958();
        break;
    case 30:
        func_0C5CC0();
        break;
    case 31:
        func_0C6630();
        break;
    case 32:
        func_0C7C60();
        break;
    case 33:
        func_0C8538();
        break;
    case 14:
        func_0CB6C8();
        break;
    case 15:
        func_0BE498();
        break;
    case 19:
        func_0CFE00();
        break;
    case 16:
        func_0BC748();
        break;
    case 17:
        func_0BA3B8();
        break;
    default:
        func_0B4D80(0);
        break;
    }

    func_0A9828();
    if (func_027930(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_09A148)(1);
        D_001C7058 = 0;
        func_08CCA8(D_001C705C);
    }
    func_0A9860();
    func_0A28B0();
    func_09A9A8(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
