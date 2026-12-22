/* RAC5 role
 * Symbol: func_018B80
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_029870 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x018B80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x018B80 */
extern unsigned char D_001C008D;
extern unsigned int D_001C007C;
extern int D_001FBAE8;
extern unsigned char D_001C6EEC;
extern char *D_001C4C2C;
extern unsigned char D_001C70E4;
extern unsigned int D_001C0074;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_081228(int index);
extern void func_128B68(void);
extern void func_0880F8(void);
extern void func_0191B0(void);
extern void func_0191D0(void);
extern void func_019388(void);
extern void func_019978(void);
extern void func_029870(void);
extern void func_029E80(void);
extern void func_0B5210(void);
extern void func_0B5608(void);
extern void func_019C20(void);
extern void func_019C70(void);
extern void func_019C98(void);
extern void func_019CC8(void);
extern void func_019CF0(void);
extern void func_0191D8(void);
extern void func_019288(void);
extern void func_09F830(void);
extern void func_018F28(void);
extern void func_0254E0(void);
extern void func_024568(void);
extern void func_09F878(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_027930(unsigned int bit);
extern int func_09A148(int enabled);
extern unsigned int func_0853C8(void);
extern int func_0B5B40(void);
extern int func_019AE8(void);
extern void func_0853D8(int value);
extern void func_027500(int value);

static inline int mode_is(int mode)
{
    return D_001FBAE8 == mode;
}

int func_018B80(void)
{
    int result = 0;

    D_001C008D = 0;
    MEMCARD_Test__Fi(func_081228(1));
    func_128B68();

    if (D_001C007C)
        --D_001C007C;
    else
        func_09F878(5, 0xB0000000u, 32, 32, 3, 0);

    D_001C6EEC = 0;
    func_0880F8();
    if (func_027930(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_09A148(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_09A148(0);
    }

    switch (D_001FBAE8) {
    case 1:
        func_0191B0();
        func_0191D0();
        break;
    case 4:
        func_019388();
        func_019978();
        D_001C70E4 = 0;
        ++*(unsigned int *)(D_001C4C2C + 0x13F40);
        D_001C0074 = func_0853C8();
        break;
    case 5:
        func_029870();
        func_029E80();
        ++*(unsigned int *)(D_001C4C2C + 0x13F40);
        break;
    case 6:
        if (func_0B5B40())
            func_019388();
        func_0853D8(D_001C0074);
        func_0B5210();
        func_0B5608();
        break;
    case 7:
        result = func_019AE8();
        func_019C20();
        break;
    case 8:
        func_019C70();
        func_019C98();
        break;
    case 9:
        func_019CC8();
        func_019CF0();
        break;
    case 10:
        func_0191D8();
        func_019288();
        break;
    }

    func_09F830();
    func_027500(0);
    func_018F28();
    func_0254E0();
    if (!mode_is(1))
        func_024568();
    return result;
}
