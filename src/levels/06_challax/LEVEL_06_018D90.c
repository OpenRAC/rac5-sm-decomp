/* RAC5 role
 * Symbol: func_018D90
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02A710 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x018D90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x018D90 */
extern unsigned char D_001DE30D;
extern unsigned int D_001DE2FC;
extern int D_0021C968;
extern unsigned char D_001E516C;
extern char *D_001E2EAC;
extern unsigned char D_001E5364;
extern unsigned int D_001DE2F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_080E00(int index);
extern void func_129738(void);
extern void func_087F48(void);
extern void func_0193C0(void);
extern void func_0193E0(void);
extern void func_019598(void);
extern void func_019B88(void);
extern void func_02A710(void);
extern void func_02AD20(void);
extern void func_0B6250(void);
extern void func_0B6648(void);
extern void func_019E30(void);
extern void func_019E80(void);
extern void func_019EA8(void);
extern void func_019ED8(void);
extern void func_019F00(void);
extern void func_0193E8(void);
extern void func_019498(void);
extern void func_0A0788(void);
extern void func_019138(void);
extern void func_026160(void);
extern void func_024FB8(void);
extern void func_0A07D0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0287D8(unsigned int bit);
extern int func_09B0A0(int enabled);
extern unsigned int func_084FD8(void);
extern int func_0B6B80(void);
extern int func_019CF8(void);
extern void func_084FE8(int value);
extern void func_0283A8(int value);

static inline int mode_is(int mode)
{
    return D_0021C968 == mode;
}

int func_018D90(void)
{
    int result = 0;

    D_001DE30D = 0;
    MEMCARD_Test__Fi(func_080E00(1));
    func_129738();

    if (D_001DE2FC)
        --D_001DE2FC;
    else
        func_0A07D0(5, 0xB0000000u, 32, 32, 3, 0);

    D_001E516C = 0;
    func_087F48();
    if (func_0287D8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_09B0A0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_09B0A0(0);
    }

    switch (D_0021C968) {
    case 1:
        func_0193C0();
        func_0193E0();
        break;
    case 4:
        func_019598();
        func_019B88();
        D_001E5364 = 0;
        ++*(unsigned int *)(D_001E2EAC + 0x13F40);
        D_001DE2F4 = func_084FD8();
        break;
    case 5:
        func_02A710();
        func_02AD20();
        ++*(unsigned int *)(D_001E2EAC + 0x13F40);
        break;
    case 6:
        if (func_0B6B80())
            func_019598();
        func_084FE8(D_001DE2F4);
        func_0B6250();
        func_0B6648();
        break;
    case 7:
        result = func_019CF8();
        func_019E30();
        break;
    case 8:
        func_019E80();
        func_019EA8();
        break;
    case 9:
        func_019ED8();
        func_019F00();
        break;
    case 10:
        func_0193E8();
        func_019498();
        break;
    }

    func_0A0788();
    func_0283A8(0);
    func_019138();
    func_026160();
    if (!mode_is(1))
        func_024FB8();
    return result;
}
