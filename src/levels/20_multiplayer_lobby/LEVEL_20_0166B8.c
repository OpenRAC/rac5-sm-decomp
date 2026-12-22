/* RAC5 role
 * Symbol: func_0166B8
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the multiplayer display and of the current
 *   mode.
 * Evidence: It calls func_026830 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0166B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0166B8 */
extern unsigned char D_000FD57D;
extern unsigned int D_000FD56C;
extern int D_00136268;
extern unsigned char D_0010697C;
extern char *D_00104194;
extern unsigned char D_00106B14;
extern unsigned int D_000FD564;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_067138(int index);
extern void func_0E2BB0(void);
extern void func_06DE50(void);
extern void func_016CF0(void);
extern void func_016D68(void);
extern void func_016F20(void);
extern void func_017530(void);
extern void func_026830(void);
extern void func_026E40(void);
extern void func_094EE0(void);
extern void func_0953C8(void);
extern void func_017A58(void);
extern void func_017AA8(void);
extern void func_017AD0(void);
extern void func_017B00(void);
extern void func_017B28(void);
extern void func_016D70(void);
extern void func_016E20(void);
extern void func_07F818(void);
extern void func_016A58(void);
extern void func_0223F0(void);
extern void func_021078(void);
extern void func_07F860(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_024940(unsigned int bit);
extern int func_07A288(int enabled);
extern unsigned int func_06B378(void);
extern int func_095BA0(void);
extern int func_017920(void);
extern void func_06B388(int value);
extern void func_024520(int value);

static inline unsigned char IsActive(void)
{
    return D_00136268 != 1;
}

int func_0166B8(void)
{
    int result = 0;

    D_000FD57D = 0;
    MEMCARD_Test__Fi(func_067138(1));
    func_0E2BB0();

    if (D_000FD56C)
        --D_000FD56C;
    else
        func_07F860(5, 0xB0000000u, 32, 32, 3, 0);

    D_0010697C = 0;
    func_06DE50();
    if (func_024940(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_07A288(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_07A288(0);
    }

    switch (D_00136268) {
    case 1:
        func_016CF0();
        func_016D68();
        break;
    case 4:
        func_016F20();
        func_017530();
        D_00106B14 = 0;
        ++*(unsigned int *)(D_00104194 + 0x13F40);
        D_000FD564 = func_06B378();
        break;
    case 5:
        func_026830();
        func_026E40();
        ++*(unsigned int *)(D_00104194 + 0x13F40);
        break;
    case 6:
        if (func_095BA0())
            func_016F20();
        func_06B388(0);
        func_094EE0();
        func_0953C8();
        break;
    case 7:
        result = func_017920();
        func_017A58();
        break;
    case 8:
        func_017AA8();
        func_017AD0();
        break;
    case 9:
        func_017B00();
        func_017B28();
        break;
    case 10:
        func_016D70();
        func_016E20();
        break;
    }

    func_07F818();
    func_024520(0);
    func_016A58();
    func_0223F0();
    if (IsActive())
        func_021078();
    return result;
}
