/* RAC5 role
 * Symbol: func_016778
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_025AA0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x016778, LEVEL_21.REL + 0x016778; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x016778 */
extern unsigned char D_00144075;
extern unsigned int D_00144064;
extern int D_00177D68;
extern unsigned char D_0014AEEC;
extern char *D_00148C2C;
extern unsigned char D_0014B0E4;
extern unsigned int D_0014405C;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_06C668(int index);
extern void func_0F1F30(void);
extern void func_0732C8(void);
extern void func_016DA8(void);
extern void func_016DC8(void);
extern void func_016F80(void);
extern void func_017570(void);
extern void func_025AA0(void);
extern void func_0260B0(void);
extern void func_09BF98(void);
extern void func_09C390(void);
extern void func_017818(void);
extern void func_017868(void);
extern void func_017890(void);
extern void func_0178C0(void);
extern void func_0178E8(void);
extern void func_016DD0(void);
extern void func_016E80(void);
extern void func_086880(void);
extern void func_016B20(void);
extern void func_021B60(void);
extern void func_020AF8(void);
extern void func_0868C8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_023BC8(unsigned int bit);
extern int func_081230(int enabled);
extern unsigned int func_0707D8(void);
extern int func_09C8C8(void);
extern int func_0176E0(void);
extern void func_0707E8(int value);
extern void func_023798(int value);

static inline int mode_is(int mode)
{
    return D_00177D68 == mode;
}

int func_016778(void)
{
    int result = 0;

    D_00144075 = 0;
    MEMCARD_Test__Fi(func_06C668(1));
    func_0F1F30();

    if (D_00144064)
        --D_00144064;
    else
        func_0868C8(5, 0xB0000000u, 32, 32, 3, 0);

    D_0014AEEC = 0;
    func_0732C8();
    if (func_023BC8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_081230(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_081230(0);
    }

    switch (D_00177D68) {
    case 1:
        func_016DA8();
        func_016DC8();
        break;
    case 4:
        func_016F80();
        func_017570();
        D_0014B0E4 = 0;
        ++*(unsigned int *)(D_00148C2C + 0x13F40);
        D_0014405C = func_0707D8();
        break;
    case 5:
        func_025AA0();
        func_0260B0();
        ++*(unsigned int *)(D_00148C2C + 0x13F40);
        break;
    case 6:
        if (func_09C8C8())
            func_016F80();
        func_0707E8(D_0014405C);
        func_09BF98();
        func_09C390();
        break;
    case 7:
        result = func_0176E0();
        func_017818();
        break;
    case 8:
        func_017868();
        func_017890();
        break;
    case 9:
        func_0178C0();
        func_0178E8();
        break;
    case 10:
        func_016DD0();
        func_016E80();
        break;
    }

    func_086880();
    func_023798(0);
    func_016B20();
    func_021B60();
    if (!mode_is(1))
        func_020AF8();
    return result;
}
