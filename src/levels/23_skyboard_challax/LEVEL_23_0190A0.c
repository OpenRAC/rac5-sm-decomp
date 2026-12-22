/* RAC5 role
 * Symbol: func_0190A0
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_029EA0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0190A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0190A0 */
extern unsigned char D_001C280D;
extern unsigned int D_001C27FC;
extern int D_001FD068;
extern unsigned char D_001C966C;
extern char *D_001C73AC;
extern unsigned char D_001C9864;
extern unsigned int D_001C27F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_07DE48(int index);
extern void func_1247E0(void);
extern void func_084D18(void);
extern void func_0196D0(void);
extern void func_0196F0(void);
extern void func_0198A8(void);
extern void func_019E98(void);
extern void func_029EA0(void);
extern void func_02A4B0(void);
extern void func_0B26E8(void);
extern void func_0B2AE0(void);
extern void func_01A140(void);
extern void func_01A190(void);
extern void func_01A1B8(void);
extern void func_01A1E8(void);
extern void func_01A210(void);
extern void func_0196F8(void);
extern void func_0197A8(void);
extern void func_09CCF8(void);
extern void func_019448(void);
extern void func_025908(void);
extern void func_024990(void);
extern void func_09CD40(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_027F60(unsigned int bit);
extern int func_097610(int enabled);
extern unsigned int func_081FE8(void);
extern int func_0B3018(void);
extern int func_01A008(void);
extern void func_081FF8(int value);
extern void func_027B30(int value);

static inline int mode_is(int mode)
{
    return D_001FD068 == mode;
}

int func_0190A0(void)
{
    int result = 0;

    D_001C280D = 0;
    MEMCARD_Test__Fi(func_07DE48(1));
    func_1247E0();

    if (D_001C27FC)
        --D_001C27FC;
    else
        func_09CD40(5, 0xB0000000u, 32, 32, 3, 0);

    D_001C966C = 0;
    func_084D18();
    if (func_027F60(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_097610(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_097610(0);
    }

    switch (D_001FD068) {
    case 1:
        func_0196D0();
        func_0196F0();
        break;
    case 4:
        func_0198A8();
        func_019E98();
        D_001C9864 = 0;
        ++*(unsigned int *)(D_001C73AC + 0x13F40);
        D_001C27F4 = func_081FE8();
        break;
    case 5:
        func_029EA0();
        func_02A4B0();
        ++*(unsigned int *)(D_001C73AC + 0x13F40);
        break;
    case 6:
        if (func_0B3018())
            func_0198A8();
        func_081FF8(D_001C27F4);
        func_0B26E8();
        func_0B2AE0();
        break;
    case 7:
        result = func_01A008();
        func_01A140();
        break;
    case 8:
        func_01A190();
        func_01A1B8();
        break;
    case 9:
        func_01A1E8();
        func_01A210();
        break;
    case 10:
        func_0196F8();
        func_0197A8();
        break;
    }

    func_09CCF8();
    func_027B30(0);
    func_019448();
    func_025908();
    if (!mode_is(1))
        func_024990();
    return result;
}
