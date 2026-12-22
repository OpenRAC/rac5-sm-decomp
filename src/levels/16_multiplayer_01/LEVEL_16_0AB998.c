/* RAC5 role
 * Symbol: func_0AB998
 * Name: CloseMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the teardown function of the current menu mode.
 * Evidence: Its case table has 56 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0AB998; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0AB998 */
typedef struct {
    unsigned int words[3];
    void (*enter)(void);
    void (*leave)(void);
} ModeCallbacks;

extern unsigned int D_00276980;
extern const ModeCallbacks D_001BA9EC[];

extern void func_0BA990(void);
extern void func_0B4810(void);
extern void func_0C3BD8(void);
extern void func_0B1778(void);
extern void func_0B8F30(void);
extern void func_0AF688(void);
extern void func_0AFEF8(void);
extern void func_0C04C8(void);
extern void func_0BB620(void);
extern void func_0C4790(void);
extern void func_0C4D38(void);
extern void func_0C5310(void);
extern void func_0C5698(void);
extern void func_0ADC10(void);
extern void func_0AEAB8(void);
extern void func_0B2D10(void);
extern void func_0B2DB8(void);
extern void func_0B3830(void);
extern void func_0B5748(void);
extern void func_0B90F8(void);
extern void func_0B3B28(void);
extern void func_0B87F8(void);
extern void func_0B9228(void);
extern void func_0B32C8(void);
extern void func_0BB708(void);
extern void func_0BBCA0(void);
extern void func_0BC980(void);
extern void func_0BDE68(void);
extern void func_0BE4C0(void);
extern void func_0C1EF8(void);
extern void func_0B4400(void);
extern void func_0C5BF0(void);
extern void func_0B2978(void);
extern void func_0AFFA0(void);
extern void func_11C358(void);

void func_0AB998(void)
{
    unsigned int mode = D_00276980;

    if (mode >= 39 && mode < 54) {
        ((const ModeCallbacks *)(mode * sizeof(ModeCallbacks) + (unsigned int)D_001BA9EC))->leave();
        return;
    }

    switch (mode) {
    case 1:
        func_0BA990();
        break;
    case 2:
        func_0B4810();
        break;
    case 4:
        func_0C3BD8();
        break;
    case 5:
        func_0B1778();
        break;
    case 6:
        func_0B8F30();
        break;
    case 7:
        func_0AF688();
        break;
    case 8:
        func_0AFEF8();
        break;
    case 9:
    case 18:
        func_0C04C8();
        break;
    case 10:
        func_0BB620();
        break;
    case 11:
        func_0C4790();
        break;
    case 21:
        func_0C4D38();
        break;
    case 22:
        func_0C5310();
        break;
    case 24:
        func_0C5698();
        break;
    case 12:
        func_0ADC10();
        break;
    case 20:
        func_0AEAB8();
        break;
    case 13:
        func_0B2D10();
        break;
    case 26:
        func_0B2DB8();
        break;
    case 27:
        func_0B3830();
        break;
    case 56:
        func_0B5748();
        break;
    case 34:
        func_0B90F8();
        break;
    case 35:
        func_0B3B28();
        break;
    case 38:
        func_0B87F8();
        break;
    case 37:
        func_0B9228();
        break;
    case 28:
        func_0B32C8();
        break;
    case 29:
        func_0BB708();
        break;
    case 30:
        func_0BBCA0();
        break;
    case 31:
        func_0BC980();
        break;
    case 32:
        func_0BDE68();
        break;
    case 33:
        func_0BE4C0();
        break;
    case 14:
        func_0C1EF8();
        break;
    case 15:
        func_0B4400();
        break;
    case 19:
        func_0C5BF0();
        break;
    case 16:
        func_0B2978();
        break;
    case 17:
        func_0AFFA0();
        break;
    case 36:
        func_11C358();
        break;
    }
}
