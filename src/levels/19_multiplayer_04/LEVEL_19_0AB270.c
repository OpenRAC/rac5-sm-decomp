/* RAC5 role
 * Symbol: func_0AB270
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the teardown function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0AB270; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0AB270 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276B00;
extern const ModeCallbacks D_001BBB64[];

extern void func_0BA268(void);
extern void func_0B40E8(void);
extern void func_0C34B0(void);
extern void func_0B1050(void);
extern void func_0B8808(void);
extern void func_0AEF60(void);
extern void func_0AF7D0(void);
extern void func_0BFDA0(void);
extern void func_0BAEF8(void);
extern void func_0C4068(void);
extern void func_0C4610(void);
extern void func_0C4BE8(void);
extern void func_0C4F70(void);
extern void func_0AD4E8(void);
extern void func_0AE390(void);
extern void func_0B25E8(void);
extern void func_0B2690(void);
extern void func_0B3108(void);
extern void func_0B5020(void);
extern void func_0B89D0(void);
extern void func_0B3400(void);
extern void func_0B80D0(void);
extern void func_0B8B00(void);
extern void func_0B2BA0(void);
extern void func_0BAFE0(void);
extern void func_0BB578(void);
extern void func_0BC258(void);
extern void func_0BD740(void);
extern void func_0BDD98(void);
extern void func_0C17D0(void);
extern void func_0B3CD8(void);
extern void func_0C54C8(void);
extern void func_0B2250(void);
extern void func_0AF878(void);
extern void func_11CCC8(void);

void func_0AB270(void)
{
    unsigned int mode = D_00276B00;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BBB64))->leave();
        return;
    }

    switch (mode) {
    case 1:
        func_0BA268();
        break;
    case 2:
        func_0B40E8();
        break;
    case 4:
        func_0C34B0();
        break;
    case 5:
        func_0B1050();
        break;
    case 6:
        func_0B8808();
        break;
    case 7:
        func_0AEF60();
        break;
    case 8:
        func_0AF7D0();
        break;
    case 9:
    case 18:
        func_0BFDA0();
        break;
    case 10:
        func_0BAEF8();
        break;
    case 11:
        func_0C4068();
        break;
    case 21:
        func_0C4610();
        break;
    case 22:
        func_0C4BE8();
        break;
    case 24:
        func_0C4F70();
        break;
    case 12:
        func_0AD4E8();
        break;
    case 20:
        func_0AE390();
        break;
    case 13:
        func_0B25E8();
        break;
    case 26:
        func_0B2690();
        break;
    case 27:
        func_0B3108();
        break;
    case 56:
        func_0B5020();
        break;
    case 34:
        func_0B89D0();
        break;
    case 35:
        func_0B3400();
        break;
    case 38:
        func_0B80D0();
        break;
    case 37:
        func_0B8B00();
        break;
    case 28:
        func_0B2BA0();
        break;
    case 29:
        func_0BAFE0();
        break;
    case 30:
        func_0BB578();
        break;
    case 31:
        func_0BC258();
        break;
    case 32:
        func_0BD740();
        break;
    case 33:
        func_0BDD98();
        break;
    case 14:
        func_0C17D0();
        break;
    case 15:
        func_0B3CD8();
        break;
    case 19:
        func_0C54C8();
        break;
    case 16:
        func_0B2250();
        break;
    case 17:
        func_0AF878();
        break;
    case 36:
        func_11CCC8();
        break;
    }
}
