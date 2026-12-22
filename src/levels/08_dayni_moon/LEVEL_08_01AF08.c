/* RAC5 role
 * Symbol: func_01AF08
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02CAA8 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01AF08; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x01AF08 */
extern unsigned char D_00237F8D;
extern unsigned int D_00237F7C;
extern int D_0027EE68;
extern unsigned char D_0023F12C;
extern char *D_0023CB2C;
extern unsigned char D_0023F324;
extern unsigned int D_00237F74;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_08FFD8(int index);
extern void func_1445A0(void);
extern void func_097218(void);
extern void func_01B538(void);
extern void func_01B558(void);
extern void func_01B710(void);
extern void func_01BD00(void);
extern void func_02CAA8(void);
extern void func_02D0B8(void);
extern void func_0C6870(void);
extern void func_0C6C68(void);
extern void func_01BFA8(void);
extern void func_01BFF8(void);
extern void func_01C020(void);
extern void func_01C050(void);
extern void func_01C078(void);
extern void func_01B560(void);
extern void func_01B610(void);
extern void func_0B08B0(void);
extern void func_01B2B0(void);
extern void func_0281D8(void);
extern void func_0271C8(void);
extern void func_0B08F8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02A968(unsigned int bit);
extern int func_0AB1C8(int enabled);
extern unsigned int func_0942A8(void);
extern int func_0C71A0(void);
extern int func_01BE70(void);
extern void func_0942B8(int value);
extern void func_02A538(int value);

static inline int mode_is(int mode)
{
    return D_0027EE68 == mode;
}

int func_01AF08(void)
{
    int result = 0;

    D_00237F8D = 0;
    MEMCARD_Test__Fi(func_08FFD8(1));
    func_1445A0();

    if (D_00237F7C)
        --D_00237F7C;
    else
        func_0B08F8(5, 0xB0000000u, 32, 32, 3, 0);

    D_0023F12C = 0;
    func_097218();
    if (func_02A968(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0AB1C8(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0AB1C8(0);
    }

    switch (D_0027EE68) {
    case 1:
        func_01B538();
        func_01B558();
        break;
    case 4:
        func_01B710();
        func_01BD00();
        D_0023F324 = 0;
        ++*(unsigned int *)(D_0023CB2C + 0x13F40);
        D_00237F74 = func_0942A8();
        break;
    case 5:
        func_02CAA8();
        func_02D0B8();
        ++*(unsigned int *)(D_0023CB2C + 0x13F40);
        break;
    case 6:
        if (func_0C71A0())
            func_01B710();
        func_0942B8(D_00237F74);
        func_0C6870();
        func_0C6C68();
        break;
    case 7:
        result = func_01BE70();
        func_01BFA8();
        break;
    case 8:
        func_01BFF8();
        func_01C020();
        break;
    case 9:
        func_01C050();
        func_01C078();
        break;
    case 10:
        func_01B560();
        func_01B610();
        break;
    }

    func_0B08B0();
    func_02A538(0);
    func_01B2B0();
    func_0281D8();
    if (!mode_is(1))
        func_0271C8();
    return result;
}
