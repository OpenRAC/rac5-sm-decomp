/* RAC5 role
 * Symbol: func_0ABC38
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the setup function of the current menu mode.
 * Evidence: It calls func_0C39F0 (ResetWeaponGridView), func_0BB440
 *   (OpenSelectionGrid), func_0ADA00 (ResetOverlayView), func_0BC7A8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0ABC38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0ABC38 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276980;
extern const ModeCallbacks D_001BA9EC[];

typedef struct { float f[4]; } Vec4;
extern float D_001AAA9C, D_001AAAA0;
extern Vec4 D_002769D0;
extern void func_0B4718(float, float);
extern void func_0B4730(Vec4 *);

extern void func_0B3DF8(void);
extern void func_0B4818(void);
extern void func_0C39F0(void);
extern void func_0B1668(void);
extern void func_0B8E70(void);
extern void func_0B9470(void);
extern void func_0AF658(void);
extern void func_0AFEC8(void);
extern void func_0BFE20(void);
extern void func_0BB440(void);
extern void func_0C4148(void);
extern void func_0C4858(void);
extern void func_0C52F0(void);
extern void func_0C5678(void);
extern void func_0ADA00(void);
extern void func_0AE410(void);
extern void func_0B2CC8(void);
extern void func_0B2D98(void);
extern void func_0B3760(void);
extern void func_0B55C8(void);
extern void func_0B90C8(void);
extern void func_0B3AB0(void);
extern void func_0B87C8(void);
extern void func_0B9220(void);
extern void func_0B31D8(void);
extern void func_0BB6E8(void);
extern void func_0BBC50(void);
extern void func_0BC7A8(void);
extern void func_0BDD10(void);
extern void func_0BE460(void);
extern void func_0C1990(void);
extern void func_0B42E0(void);
extern void func_0C5BC8(void);
extern void func_0B1FC0(void);
extern void func_0AFF80(void);
extern void func_11C2E0(void);

void func_0ABC38(void)
{
    unsigned int mode = D_00276980;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BA9EC))->enter();
        return;
    }

    switch (mode) {
    case 3:
        func_0B3DF8();
        break;
    case 2:
        func_0B4718(D_001AAA9C, D_001AAAA0);
        func_0B4730(&D_002769D0);
        func_0B4818();
        break;
    case 4:
        func_0C39F0();
        break;
    case 5:
        func_0B1668();
        break;
    case 6:
        func_0B8E70();
        break;
    case 1:
        func_0B9470();
        break;
    case 7:
        func_0AF658();
        break;
    case 8:
        func_0AFEC8();
        break;
    case 9:
    case 18:
        func_0BFE20();
        break;
    case 10:
        func_0BB440();
        break;
    case 11:
        func_0C4148();
        break;
    case 21:
        func_0C4858();
        break;
    case 22:
        func_0C52F0();
        break;
    case 24:
        func_0C5678();
        break;
    case 12:
        func_0ADA00();
        break;
    case 20:
        func_0AE410();
        break;
    case 13:
        func_0B2CC8();
        break;
    case 26:
        func_0B2D98();
        break;
    case 27:
        func_0B3760();
        break;
    case 56:
        func_0B55C8();
        break;
    case 34:
        func_0B90C8();
        break;
    case 35:
        func_0B3AB0();
        break;
    case 38:
        func_0B87C8();
        break;
    case 37:
        func_0B9220();
        break;
    case 28:
        func_0B31D8();
        break;
    case 29:
        func_0BB6E8();
        break;
    case 30:
        func_0BBC50();
        break;
    case 31:
        func_0BC7A8();
        break;
    case 32:
        func_0BDD10();
        break;
    case 33:
        func_0BE460();
        break;
    case 14:
        func_0C1990();
        break;
    case 15:
        func_0B42E0();
        break;
    case 19:
        func_0C5BC8();
        break;
    case 16:
        func_0B1FC0();
        break;
    case 17:
        func_0AFF80();
        break;
    case 36:
        func_11C2E0();
        break;
    }
}
