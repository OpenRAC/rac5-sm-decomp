/* RAC5 role
 * Symbol: func_0AB178
 * Name: OpenMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the setup function of the current menu mode.
 * Evidence: It calls func_0C2F30 (ResetWeaponGridView), func_0BA980
 *   (OpenSelectionGrid), func_0ACF40 (ResetOverlayView), func_0BBCE8
 *   (OpenItemSetScreen). Its case table has 56 entries. The meaning of the
 *   single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0AB178; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0AB178 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00267C80;
extern const ModeCallbacks D_001ADFE4[];

typedef struct { float f[4]; } Vec4;
extern float D_0019E09C, D_0019E0A0;
extern Vec4 D_00267CD0;
extern void func_0B3C58(float, float);
extern void func_0B3C70(Vec4 *);

extern void func_0B3338(void);
extern void func_0B3D58(void);
extern void func_0C2F30(void);
extern void func_0B0BA8(void);
extern void func_0B83B0(void);
extern void func_0B89B0(void);
extern void func_0AEB98(void);
extern void func_0AF408(void);
extern void func_0BF360(void);
extern void func_0BA980(void);
extern void func_0C3688(void);
extern void func_0C3D98(void);
extern void func_0C4830(void);
extern void func_0C4BB8(void);
extern void func_0ACF40(void);
extern void func_0AD950(void);
extern void func_0B2208(void);
extern void func_0B22D8(void);
extern void func_0B2CA0(void);
extern void func_0B4B08(void);
extern void func_0B8608(void);
extern void func_0B2FF0(void);
extern void func_0B7D08(void);
extern void func_0B8760(void);
extern void func_0B2718(void);
extern void func_0BAC28(void);
extern void func_0BB190(void);
extern void func_0BBCE8(void);
extern void func_0BD250(void);
extern void func_0BD9A0(void);
extern void func_0C0ED0(void);
extern void func_0B3820(void);
extern void func_0C5108(void);
extern void func_0B1500(void);
extern void func_0AF4C0(void);
extern void func_11BC58(void);

void func_0AB178(void)
{
    unsigned int mode = D_00267C80;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001ADFE4))->enter();
        return;
    }

    switch (mode) {
    case 3:
        func_0B3338();
        break;
    case 2:
        func_0B3C58(D_0019E09C, D_0019E0A0);
        func_0B3C70(&D_00267CD0);
        func_0B3D58();
        break;
    case 4:
        func_0C2F30();
        break;
    case 5:
        func_0B0BA8();
        break;
    case 6:
        func_0B83B0();
        break;
    case 1:
        func_0B89B0();
        break;
    case 7:
        func_0AEB98();
        break;
    case 8:
        func_0AF408();
        break;
    case 9:
    case 18:
        func_0BF360();
        break;
    case 10:
        func_0BA980();
        break;
    case 11:
        func_0C3688();
        break;
    case 21:
        func_0C3D98();
        break;
    case 22:
        func_0C4830();
        break;
    case 24:
        func_0C4BB8();
        break;
    case 12:
        func_0ACF40();
        break;
    case 20:
        func_0AD950();
        break;
    case 13:
        func_0B2208();
        break;
    case 26:
        func_0B22D8();
        break;
    case 27:
        func_0B2CA0();
        break;
    case 56:
        func_0B4B08();
        break;
    case 34:
        func_0B8608();
        break;
    case 35:
        func_0B2FF0();
        break;
    case 38:
        func_0B7D08();
        break;
    case 37:
        func_0B8760();
        break;
    case 28:
        func_0B2718();
        break;
    case 29:
        func_0BAC28();
        break;
    case 30:
        func_0BB190();
        break;
    case 31:
        func_0BBCE8();
        break;
    case 32:
        func_0BD250();
        break;
    case 33:
        func_0BD9A0();
        break;
    case 14:
        func_0C0ED0();
        break;
    case 15:
        func_0B3820();
        break;
    case 19:
        func_0C5108();
        break;
    case 16:
        func_0B1500();
        break;
    case 17:
        func_0AF4C0();
        break;
    case 36:
        func_11BC58();
        break;
    }
}
