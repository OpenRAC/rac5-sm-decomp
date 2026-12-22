/* RAC5 role
 * Symbol: func_0BD090
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BF028 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BD090; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BD090 */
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

extern Scene D_00331E30;
extern unsigned char D_00205A05, D_00205A8C, D_001F840D;
extern unsigned char D_001FF26C, D_001FF3D8;
extern int D_001FF3DC;
extern float D_00205A0C, D_00205A10;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01A2E8(int);
extern void func_0A1BB8(float, float);
extern void func_0A1C90(float, float);
extern void func_0A1BD8(void);
extern void func_000D90(unsigned int);
extern void func_0011A0(float);
extern void func_000E00(void);
extern void func_0B1150(void);
extern int func_130C10(int);
extern unsigned char func_000DE0(int);
extern void func_000FB8(void);
extern void func_02A480(Matrix *, Matrix *);
extern unsigned int func_000F58(void);
extern void func_099498(Matrix *, float *, Matrix *, int);
extern void func_01A690(int);
extern int func_02A1C8(unsigned int);
extern int func_0A19B0(int);
extern void func_094218(int);
extern void func_0AA130(void);
extern void func_0A9F98(int, float *);
extern void func_0CBE70(void);
extern void func_0C5C78(void);
extern void func_0C6D58(void);
extern void func_0D4A18(void);
extern void func_0C2DF8(void);
extern void func_0CAEB8(void);
extern void func_0C1018(void);
extern void func_0C18C0(void);
extern void func_0D1170(void);
extern void func_0CCAC8(void);
extern void func_0D5B18(void);
extern void func_0D6AA8(void);
extern void func_0D7060(void);
extern void func_0D73E8(void);
extern void func_0BF028(void);
extern void func_0BFDD8(void);
extern void func_0C4AC0(void);
extern void func_0C4C58(void);
extern void func_0C53E8(void);
extern void func_0C7548(void);
extern void func_0CB138(void);
extern void func_0C5940(void);
extern void func_0CA7B8(void);
extern void func_0CB290(void);
extern void func_0C4EB0(void);
extern void func_0CD450(void);
extern void func_0CD7B8(void);
extern void func_0CE128(void);
extern void func_0CF758(void);
extern void func_0D0030(void);
extern void func_0D31C8(void);
extern void func_0C5F48(void);
extern void func_0D78F0(void);
extern void func_0C41D0(void);
extern void func_0C1E40(void);
extern void func_0BC838(char *);
extern void func_0B10C8(void);
extern void func_0B1100(void);
extern void func_0AA150(void);
extern void func_0A2248(int, unsigned int);

void func_0BD090(void)
{
    if (!D_00205A05) {
        return;
    }
    if (D_00205A8C) {
        goto restore_aspect;
    }

    func_01A2E8(1);
    func_0A1BB8(1.0f, 1.0f);
    func_0A1C90(0.0f, 0.0f);
    func_0A1BD8();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000D90(0);
    func_0011A0(D_00205A0C);
    func_000E00();

    if (D_00331E30.mode == 31) {
        func_0B1150();
    } else {
        int menu = func_130C10(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001F840D && func_000DE0(view)) {
                    func_000D90(view);
                    func_000FB8();
                    func_02A480(&first, &second);
                    func_099498((Matrix *)func_000F58(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_000DE0(view)) {
                    func_000D90(view);
                    func_000FB8();
                    func_01A690(view);
                }
            }
            func_0B1150();
        }
    }

    if (func_02A1C8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A19B0)(0);
        D_001FF26C = 0;
        D_001FF3D8 = 0;
        func_094218(D_001FF3DC);
    }
    g_AspectRatioMult = 1.0f;
    func_000D90(0);
    func_0011A0(D_00205A10);
    func_000FB8();
    func_0AA130();

    switch (D_00331E30.mode) {
    case 1:
        func_0CBE70();
        break;
    case 3:
        func_0C5C78();
        break;
    case 2:
        func_0C6D58();
        break;
    case 4:
        func_0D4A18();
        break;
    case 5:
        func_0C2DF8();
        break;
    case 6:
        func_0A9F98(2, 0);
        func_0CAEB8();
        break;
    case 7:
        func_0C1018();
        break;
    case 8:
        func_0C18C0();
        break;
    case 9:
    case 18:
        func_0D1170();
        break;
    case 10:
        func_0CCAC8();
        break;
    case 11:
        func_0D5B18();
        break;
    case 21:
        func_0D6AA8();
        break;
    case 22:
        func_0D7060();
        break;
    case 24:
        func_0D73E8();
        break;
    case 12:
        func_0BF028();
        break;
    case 20:
        func_0BFDD8();
        break;
    case 13:
        func_0C4AC0();
        break;
    case 26:
        func_0C4C58();
        break;
    case 27:
        func_0C53E8();
        break;
    case 56:
        func_0C7548();
        break;
    case 34:
        func_0CB138();
        break;
    case 35:
        func_0C5940();
        break;
    case 38:
        func_0CA7B8();
        break;
    case 37:
        func_0CB290();
        break;
    case 28:
        func_0C4EB0();
        break;
    case 29:
        func_0CD450();
        break;
    case 30:
        func_0CD7B8();
        break;
    case 31:
        func_0CE128();
        break;
    case 32:
        func_0CF758();
        break;
    case 33:
        func_0D0030();
        break;
    case 14:
        func_0D31C8();
        break;
    case 15:
        func_0C5F48();
        break;
    case 19:
        func_0D78F0();
        break;
    case 16:
        func_0C41D0();
        break;
    case 17:
        func_0C1E40();
        break;
    default:
        func_0BC838(0);
        break;
    }

    func_0B10C8();
    if (func_02A1C8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A19B0)(1);
        D_001FF3D8 = 0;
        func_094218(D_001FF3DC);
    }
    func_0B1100();
    func_0AA150();
    func_0A2248(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
