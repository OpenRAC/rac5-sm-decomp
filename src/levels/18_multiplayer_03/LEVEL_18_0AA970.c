/* RAC5 role
 * Symbol: func_0AA970
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the teardown function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AA970; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AA970 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276D00;
extern const ModeCallbacks D_001BBE6C[];

extern void func_0B9968(void);
extern void func_0B37E8(void);
extern void func_0C2BB0(void);
extern void func_0B0750(void);
extern void func_0B7F08(void);
extern void func_0AE660(void);
extern void func_0AEED0(void);
extern void func_0BF4A0(void);
extern void func_0BA5F8(void);
extern void func_0C3768(void);
extern void func_0C3D10(void);
extern void func_0C42E8(void);
extern void func_0C4670(void);
extern void func_0ACBE8(void);
extern void func_0ADA90(void);
extern void func_0B1CE8(void);
extern void func_0B1D90(void);
extern void func_0B2808(void);
extern void func_0B4720(void);
extern void func_0B80D0(void);
extern void func_0B2B00(void);
extern void func_0B77D0(void);
extern void func_0B8200(void);
extern void func_0B22A0(void);
extern void func_0BA6E0(void);
extern void func_0BAC78(void);
extern void func_0BB958(void);
extern void func_0BCE40(void);
extern void func_0BD498(void);
extern void func_0C0ED0(void);
extern void func_0B33D8(void);
extern void func_0C4BC8(void);
extern void func_0B1950(void);
extern void func_0AEF78(void);
extern void func_11B348(void);

void func_0AA970(void)
{
    unsigned int mode = D_00276D00;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BBE6C))->leave();
        return;
    }

    switch (mode) {
    case 1:
        func_0B9968();
        break;
    case 2:
        func_0B37E8();
        break;
    case 4:
        func_0C2BB0();
        break;
    case 5:
        func_0B0750();
        break;
    case 6:
        func_0B7F08();
        break;
    case 7:
        func_0AE660();
        break;
    case 8:
        func_0AEED0();
        break;
    case 9:
    case 18:
        func_0BF4A0();
        break;
    case 10:
        func_0BA5F8();
        break;
    case 11:
        func_0C3768();
        break;
    case 21:
        func_0C3D10();
        break;
    case 22:
        func_0C42E8();
        break;
    case 24:
        func_0C4670();
        break;
    case 12:
        func_0ACBE8();
        break;
    case 20:
        func_0ADA90();
        break;
    case 13:
        func_0B1CE8();
        break;
    case 26:
        func_0B1D90();
        break;
    case 27:
        func_0B2808();
        break;
    case 56:
        func_0B4720();
        break;
    case 34:
        func_0B80D0();
        break;
    case 35:
        func_0B2B00();
        break;
    case 38:
        func_0B77D0();
        break;
    case 37:
        func_0B8200();
        break;
    case 28:
        func_0B22A0();
        break;
    case 29:
        func_0BA6E0();
        break;
    case 30:
        func_0BAC78();
        break;
    case 31:
        func_0BB958();
        break;
    case 32:
        func_0BCE40();
        break;
    case 33:
        func_0BD498();
        break;
    case 14:
        func_0C0ED0();
        break;
    case 15:
        func_0B33D8();
        break;
    case 19:
        func_0C4BC8();
        break;
    case 16:
        func_0B1950();
        break;
    case 17:
        func_0AEF78();
        break;
    case 36:
        func_11B348();
        break;
    }
}
