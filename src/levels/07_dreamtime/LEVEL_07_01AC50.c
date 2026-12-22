/* RAC5 role
 * Symbol: func_01AC50
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02C668 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01AC50; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01AC50 */
extern unsigned char D_0020370D;
extern unsigned int D_002036FC;
extern int D_002454E8;
extern unsigned char D_0020A56C;
extern char *D_002082AC;
extern unsigned char D_0020A764;
extern unsigned int D_002036F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_08A058(int index);
extern void func_136068(void);
extern void func_091180(void);
extern void func_01B280(void);
extern void func_01B2A0(void);
extern void func_01B458(void);
extern void func_01BA48(void);
extern void func_02C668(void);
extern void func_02CC78(void);
extern void func_0BD9B0(void);
extern void func_0BDDA8(void);
extern void func_01BCF0(void);
extern void func_01BD40(void);
extern void func_01BD68(void);
extern void func_01BD98(void);
extern void func_01BDC0(void);
extern void func_01B2A8(void);
extern void func_01B358(void);
extern void func_0A7FB8(void);
extern void func_01AFF8(void);
extern void func_027F10(void);
extern void func_026F00(void);
extern void func_0A8000(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02A730(unsigned int bit);
extern int func_0A28D0(int enabled);
extern unsigned int func_08E210(void);
extern int func_0BE2E0(void);
extern int func_01BBB8(void);
extern void func_08E220(int value);
extern void func_02A300(int value);

static inline int mode_is(int mode)
{
    return D_002454E8 == mode;
}

int func_01AC50(void)
{
    int result = 0;

    D_0020370D = 0;
    MEMCARD_Test__Fi(func_08A058(1));
    func_136068();

    if (D_002036FC)
        --D_002036FC;
    else
        func_0A8000(5, 0xB0000000u, 32, 32, 3, 0);

    D_0020A56C = 0;
    func_091180();
    if (func_02A730(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A28D0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A28D0(0);
    }

    switch (D_002454E8) {
    case 1:
        func_01B280();
        func_01B2A0();
        break;
    case 4:
        func_01B458();
        func_01BA48();
        D_0020A764 = 0;
        ++*(unsigned int *)(D_002082AC + 0x13F40);
        D_002036F4 = func_08E210();
        break;
    case 5:
        func_02C668();
        func_02CC78();
        ++*(unsigned int *)(D_002082AC + 0x13F40);
        break;
    case 6:
        if (func_0BE2E0())
            func_01B458();
        func_08E220(D_002036F4);
        func_0BD9B0();
        func_0BDDA8();
        break;
    case 7:
        result = func_01BBB8();
        func_01BCF0();
        break;
    case 8:
        func_01BD40();
        func_01BD68();
        break;
    case 9:
        func_01BD98();
        func_01BDC0();
        break;
    case 10:
        func_01B2A8();
        func_01B358();
        break;
    }

    func_0A7FB8();
    func_02A300(0);
    func_01AFF8();
    func_027F10();
    if (!mode_is(1))
        func_026F00();
    return result;
}
