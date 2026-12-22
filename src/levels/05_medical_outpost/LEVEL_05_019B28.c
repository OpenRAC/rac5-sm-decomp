/* RAC5 role
 * Symbol: func_019B28
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02AFE8 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x019B28; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x019B28 */
extern unsigned char D_001DE78D;
extern unsigned int D_001DE77C;
extern int D_0021B8E8;
extern unsigned char D_001E55EC;
extern char *D_001E332C;
extern unsigned char D_001E57E4;
extern unsigned int D_001DE774;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_0858E0(int index);
extern void func_12E9E0(void);
extern void func_08C9F0(void);
extern void func_01A158(void);
extern void func_01A178(void);
extern void func_01A330(void);
extern void func_01A920(void);
extern void func_02AFE8(void);
extern void func_02B5F8(void);
extern void func_0B9EF8(void);
extern void func_0BA2F0(void);
extern void func_01ABC8(void);
extern void func_01AC18(void);
extern void func_01AC40(void);
extern void func_01AC70(void);
extern void func_01AC98(void);
extern void func_01A180(void);
extern void func_01A230(void);
extern void func_0A4578(void);
extern void func_019ED0(void);
extern void func_0269F0(void);
extern void func_025848(void);
extern void func_0A45C0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_029068(unsigned int bit);
extern int func_09EE80(int enabled);
extern unsigned int func_089A80(void);
extern int func_0BA828(void);
extern int func_01AA90(void);
extern void func_089A90(int value);
extern void func_028C38(int value);

static inline int mode_is(int mode)
{
    return D_0021B8E8 == mode;
}

int func_019B28(void)
{
    int result = 0;

    D_001DE78D = 0;
    MEMCARD_Test__Fi(func_0858E0(1));
    func_12E9E0();

    if (D_001DE77C)
        --D_001DE77C;
    else
        func_0A45C0(5, 0xB0000000u, 32, 32, 3, 0);

    D_001E55EC = 0;
    func_08C9F0();
    if (func_029068(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_09EE80(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_09EE80(0);
    }

    switch (D_0021B8E8) {
    case 1:
        func_01A158();
        func_01A178();
        break;
    case 4:
        func_01A330();
        func_01A920();
        D_001E57E4 = 0;
        ++*(unsigned int *)(D_001E332C + 0x13F40);
        D_001DE774 = func_089A80();
        break;
    case 5:
        func_02AFE8();
        func_02B5F8();
        ++*(unsigned int *)(D_001E332C + 0x13F40);
        break;
    case 6:
        if (func_0BA828())
            func_01A330();
        func_089A90(D_001DE774);
        func_0B9EF8();
        func_0BA2F0();
        break;
    case 7:
        result = func_01AA90();
        func_01ABC8();
        break;
    case 8:
        func_01AC18();
        func_01AC40();
        break;
    case 9:
        func_01AC70();
        func_01AC98();
        break;
    case 10:
        func_01A180();
        func_01A230();
        break;
    }

    func_0A4578();
    func_028C38(0);
    func_019ED0();
    func_0269F0();
    if (!mode_is(1))
        func_025848();
    return result;
}
