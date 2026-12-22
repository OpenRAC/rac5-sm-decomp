/* RAC5 role
 * Symbol: func_0B2AE0
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0B4A78 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B2AE0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B2AE0 */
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

extern Scene D_002F9E70;
extern unsigned char D_001CFE05, D_001CFE8C, D_001C280D;
extern unsigned char D_001C966C, D_001C97D8;
extern int D_001C97DC;
extern float D_001CFE0C, D_001CFE10;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_019778(int);
extern void func_0977E0(float, float);
extern void func_0978B8(float, float);
extern void func_097800(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0A6DA8(void);
extern int func_124528(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_028218(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_08E958(Matrix *, float *, Matrix *, int);
extern void func_019B20(int);
extern int func_027F60(unsigned int);
extern int func_097610(int);
extern void func_0898C8(int);
extern void func_09FD88(void);
extern void func_09FBF0(int, float *);
extern void func_0C1868(void);
extern void func_0BB6C8(void);
extern void func_0BC780(void);
extern void func_0CA408(void);
extern void func_0B8848(void);
extern void func_0C0818(void);
extern void func_0B6A68(void);
extern void func_0B7310(void);
extern void func_0C6B60(void);
extern void func_0C24C0(void);
extern void func_0CB508(void);
extern void func_0CC498(void);
extern void func_0CCA50(void);
extern void func_0CCDD8(void);
extern void func_0B4A78(void);
extern void func_0B5828(void);
extern void func_0BA510(void);
extern void func_0BA6A8(void);
extern void func_0BAE38(void);
extern void func_0BCF70(void);
extern void func_0C0A98(void);
extern void func_0BB390(void);
extern void func_0C0118(void);
extern void func_0C0C78(void);
extern void func_0BA900(void);
extern void func_0C2E48(void);
extern void func_0C31B0(void);
extern void func_0C3B20(void);
extern void func_0C5150(void);
extern void func_0C5A28(void);
extern void func_0C8BB8(void);
extern void func_0BB970(void);
extern void func_0CD2E0(void);
extern void func_0B9C20(void);
extern void func_0B7890(void);
extern void func_0B2288(char *);
extern void func_0A6D20(void);
extern void func_0A6D58(void);
extern void func_09FDA8(void);
extern void func_097E70(int, unsigned int);

void func_0B2AE0(void)
{
    if (!D_001CFE05) {
        return;
    }
    if (D_001CFE8C) {
        goto restore_aspect;
    }

    func_019778(1);
    func_0977E0(1.0f, 1.0f);
    func_0978B8(0.0f, 0.0f);
    func_097800();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_001CFE0C);
    func_001070();

    if (D_002F9E70.mode == 31) {
        func_0A6DA8();
    } else {
        int menu = func_124528(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001C280D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_028218(&first, &second);
                    func_08E958((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_019B20(view);
                }
            }
            func_0A6DA8();
        }
    }

    if (func_027F60(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_097610)(0);
        D_001C966C = 0;
        D_001C97D8 = 0;
        func_0898C8(D_001C97DC);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_001CFE10);
    func_001228();
    func_09FD88();

    switch (D_002F9E70.mode) {
    case 1:
        func_0C1868();
        break;
    case 3:
        func_0BB6C8();
        break;
    case 2:
        func_0BC780();
        break;
    case 4:
        func_0CA408();
        break;
    case 5:
        func_0B8848();
        break;
    case 6:
        func_09FBF0(2, 0);
        func_0C0818();
        break;
    case 7:
        func_0B6A68();
        break;
    case 8:
        func_0B7310();
        break;
    case 9:
    case 18:
        func_0C6B60();
        break;
    case 10:
        func_0C24C0();
        break;
    case 11:
        func_0CB508();
        break;
    case 21:
        func_0CC498();
        break;
    case 22:
        func_0CCA50();
        break;
    case 24:
        func_0CCDD8();
        break;
    case 12:
        func_0B4A78();
        break;
    case 20:
        func_0B5828();
        break;
    case 13:
        func_0BA510();
        break;
    case 26:
        func_0BA6A8();
        break;
    case 27:
        func_0BAE38();
        break;
    case 56:
        func_0BCF70();
        break;
    case 34:
        func_0C0A98();
        break;
    case 35:
        func_0BB390();
        break;
    case 38:
        func_0C0118();
        break;
    case 37:
        func_0C0C78();
        break;
    case 28:
        func_0BA900();
        break;
    case 29:
        func_0C2E48();
        break;
    case 30:
        func_0C31B0();
        break;
    case 31:
        func_0C3B20();
        break;
    case 32:
        func_0C5150();
        break;
    case 33:
        func_0C5A28();
        break;
    case 14:
        func_0C8BB8();
        break;
    case 15:
        func_0BB970();
        break;
    case 19:
        func_0CD2E0();
        break;
    case 16:
        func_0B9C20();
        break;
    case 17:
        func_0B7890();
        break;
    default:
        func_0B2288(0);
        break;
    }

    func_0A6D20();
    if (func_027F60(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_097610)(1);
        D_001C97D8 = 0;
        func_0898C8(D_001C97DC);
    }
    func_0A6D58();
    func_09FDA8();
    func_097E70(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
