/* RAC5 role
 * Symbol: func_01A2F8
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02C120 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x01A2F8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x01A2F8 */
extern unsigned char D_00207A8D;
extern unsigned int D_00207A7C;
extern int D_0024AA68;
extern unsigned char D_0020E8EC;
extern char *D_0020C62C;
extern unsigned char D_0020EAE4;
extern unsigned int D_00207A74;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_087DE0(int index);
extern void func_131430(void);
extern void func_08EF28(void);
extern void func_01A928(void);
extern void func_01A948(void);
extern void func_01AB00(void);
extern void func_01B0F0(void);
extern void func_02C120(void);
extern void func_02C730(void);
extern void func_0BB738(void);
extern void func_0BBB30(void);
extern void func_01B398(void);
extern void func_01B3E8(void);
extern void func_01B410(void);
extern void func_01B440(void);
extern void func_01B468(void);
extern void func_01A950(void);
extern void func_01AA00(void);
extern void func_0A5D38(void);
extern void func_01A6A0(void);
extern void func_027A90(void);
extern void func_026818(void);
extern void func_0A5D80(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02A1E8(unsigned int bit);
extern int func_0A0650(int enabled);
extern unsigned int func_08BFB8(void);
extern int func_0BC068(void);
extern int func_01B260(void);
extern void func_08BFC8(int value);
extern void func_029DB8(int value);

static inline int mode_is(int mode)
{
    return D_0024AA68 == mode;
}

int func_01A2F8(void)
{
    int result = 0;

    D_00207A8D = 0;
    MEMCARD_Test__Fi(func_087DE0(1));
    func_131430();

    if (D_00207A7C)
        --D_00207A7C;
    else
        func_0A5D80(5, 0xB0000000u, 32, 32, 3, 0);

    D_0020E8EC = 0;
    func_08EF28();
    if (func_02A1E8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A0650(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A0650(0);
    }

    switch (D_0024AA68) {
    case 1:
        func_01A928();
        func_01A948();
        break;
    case 4:
        func_01AB00();
        func_01B0F0();
        D_0020EAE4 = 0;
        ++*(unsigned int *)(D_0020C62C + 0x13F40);
        D_00207A74 = func_08BFB8();
        break;
    case 5:
        func_02C120();
        func_02C730();
        ++*(unsigned int *)(D_0020C62C + 0x13F40);
        break;
    case 6:
        if (func_0BC068())
            func_01AB00();
        func_08BFC8(D_00207A74);
        func_0BB738();
        func_0BBB30();
        break;
    case 7:
        result = func_01B260();
        func_01B398();
        break;
    case 8:
        func_01B3E8();
        func_01B410();
        break;
    case 9:
        func_01B440();
        func_01B468();
        break;
    case 10:
        func_01A950();
        func_01AA00();
        break;
    }

    func_0A5D38();
    func_029DB8(0);
    func_01A6A0();
    func_027A90();
    if (!mode_is(1))
        func_026818();
    return result;
}
