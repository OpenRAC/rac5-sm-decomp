/* RAC5 role
 * Symbol: func_019C10
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02C1B8 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x019C10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x019C10 */
extern unsigned char D_001F840D;
extern unsigned int D_001F83FC;
extern int D_00238FE8;
extern unsigned char D_001FF26C;
extern char *D_001FCFAC;
extern unsigned char D_001FF464;
extern unsigned int D_001F83F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_0882F0(int index);
extern void func_130EC8(void);
extern void func_08F668(void);
extern void func_01A240(void);
extern void func_01A260(void);
extern void func_01A418(void);
extern void func_01AA08(void);
extern void func_02C1B8(void);
extern void func_02C7C8(void);
extern void func_0BCC98(void);
extern void func_0BD090(void);
extern void func_01ACB0(void);
extern void func_01AD00(void);
extern void func_01AD28(void);
extern void func_01AD58(void);
extern void func_01AD80(void);
extern void func_01A268(void);
extern void func_01A318(void);
extern void func_0A70D0(void);
extern void func_019FB8(void);
extern void func_027490(void);
extern void func_026218(void);
extern void func_0A7118(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02A1C8(unsigned int bit);
extern int func_0A19B0(int enabled);
extern unsigned int func_08C588(void);
extern int func_0BD5C8(void);
extern int func_01AB78(void);
extern void func_08C598(int value);
extern void func_029D98(int value);

static inline int mode_is(int mode)
{
    return D_00238FE8 == mode;
}

int func_019C10(void)
{
    int result = 0;

    D_001F840D = 0;
    MEMCARD_Test__Fi(func_0882F0(1));
    func_130EC8();

    if (D_001F83FC)
        --D_001F83FC;
    else
        func_0A7118(5, 0xB0000000u, 32, 32, 3, 0);

    D_001FF26C = 0;
    func_08F668();
    if (func_02A1C8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A19B0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A19B0(0);
    }

    switch (D_00238FE8) {
    case 1:
        func_01A240();
        func_01A260();
        break;
    case 4:
        func_01A418();
        func_01AA08();
        D_001FF464 = 0;
        ++*(unsigned int *)(D_001FCFAC + 0x13F40);
        D_001F83F4 = func_08C588();
        break;
    case 5:
        func_02C1B8();
        func_02C7C8();
        ++*(unsigned int *)(D_001FCFAC + 0x13F40);
        break;
    case 6:
        if (func_0BD5C8())
            func_01A418();
        func_08C598(D_001F83F4);
        func_0BCC98();
        func_0BD090();
        break;
    case 7:
        result = func_01AB78();
        func_01ACB0();
        break;
    case 8:
        func_01AD00();
        func_01AD28();
        break;
    case 9:
        func_01AD58();
        func_01AD80();
        break;
    case 10:
        func_01A268();
        func_01A318();
        break;
    }

    func_0A70D0();
    func_029D98(0);
    func_019FB8();
    func_027490();
    if (!mode_is(1))
        func_026218();
    return result;
}
