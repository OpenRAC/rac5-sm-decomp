/* RAC5 role
 * Symbol: func_01A210
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02BFD0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x01A210; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x01A210 */
extern unsigned char D_0020858D;
extern unsigned int D_0020857C;
extern int D_0024A3E8;
extern unsigned char D_0020F72C;
extern char *D_0020D12C;
extern unsigned char D_0020F924;
extern unsigned int D_00208574;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_08B220(int index);
extern void func_13F4E8(void);
extern void func_0923F0(void);
extern void func_01A840(void);
extern void func_01A860(void);
extern void func_01AA18(void);
extern void func_01B008(void);
extern void func_02BFD0(void);
extern void func_02C5E0(void);
extern void func_0C1160(void);
extern void func_0C1558(void);
extern void func_01B2B0(void);
extern void func_01B300(void);
extern void func_01B328(void);
extern void func_01B358(void);
extern void func_01B380(void);
extern void func_01A868(void);
extern void func_01A918(void);
extern void func_0AB1C8(void);
extern void func_01A5B8(void);
extern void func_027840(void);
extern void func_0265C8(void);
extern void func_0AB210(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_029E98(unsigned int bit);
extern int func_0A5AE0(int enabled);
extern unsigned int func_08F480(void);
extern int func_0C1A90(void);
extern int func_01B178(void);
extern void func_08F490(int value);
extern void func_029A68(int value);

static inline int mode_is(int mode)
{
    return D_0024A3E8 == mode;
}

int func_01A210(void)
{
    int result = 0;

    D_0020858D = 0;
    MEMCARD_Test__Fi(func_08B220(1));
    func_13F4E8();

    if (D_0020857C)
        --D_0020857C;
    else
        func_0AB210(5, 0xB0000000u, 32, 32, 3, 0);

    D_0020F72C = 0;
    func_0923F0();
    if (func_029E98(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A5AE0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A5AE0(0);
    }

    switch (D_0024A3E8) {
    case 1:
        func_01A840();
        func_01A860();
        break;
    case 4:
        func_01AA18();
        func_01B008();
        D_0020F924 = 0;
        ++*(unsigned int *)(D_0020D12C + 0x13F40);
        D_00208574 = func_08F480();
        break;
    case 5:
        func_02BFD0();
        func_02C5E0();
        ++*(unsigned int *)(D_0020D12C + 0x13F40);
        break;
    case 6:
        if (func_0C1A90())
            func_01AA18();
        func_08F490(D_00208574);
        func_0C1160();
        func_0C1558();
        break;
    case 7:
        result = func_01B178();
        func_01B2B0();
        break;
    case 8:
        func_01B300();
        func_01B328();
        break;
    case 9:
        func_01B358();
        func_01B380();
        break;
    case 10:
        func_01A868();
        func_01A918();
        break;
    }

    func_0AB1C8();
    func_029A68(0);
    func_01A5B8();
    func_027840();
    if (!mode_is(1))
        func_0265C8();
    return result;
}
