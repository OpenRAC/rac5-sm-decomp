/* RAC5 role
 * Symbol: func_01A590
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02C330 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x01A590; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x01A590 */
extern unsigned char D_001EF40D;
extern unsigned int D_001EF3FC;
extern int D_0022FBE8;
extern unsigned char D_001F626C;
extern char *D_001F3FAC;
extern unsigned char D_001F6464;
extern unsigned int D_001EF3F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_087F88(int index);
extern void func_133068(void);
extern void func_08F2F8(void);
extern void func_01ABC0(void);
extern void func_01ABE0(void);
extern void func_01AD98(void);
extern void func_01B388(void);
extern void func_02C330(void);
extern void func_02C940(void);
extern void func_0BB950(void);
extern void func_0BBD48(void);
extern void func_01B630(void);
extern void func_01B680(void);
extern void func_01B6A8(void);
extern void func_01B6D8(void);
extern void func_01B700(void);
extern void func_01ABE8(void);
extern void func_01AC98(void);
extern void func_0A5FB8(void);
extern void func_01A938(void);
extern void func_027BB0(void);
extern void func_026938(void);
extern void func_0A6000(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02A3F0(unsigned int bit);
extern int func_0A08C8(int enabled);
extern unsigned int func_08C1B0(void);
extern int func_0BC280(void);
extern int func_01B4F8(void);
extern void func_08C1C0(int value);
extern void func_029FC0(int value);

static inline int mode_is(int mode)
{
    return D_0022FBE8 == mode;
}

int func_01A590(void)
{
    int result = 0;

    D_001EF40D = 0;
    MEMCARD_Test__Fi(func_087F88(1));
    func_133068();

    if (D_001EF3FC)
        --D_001EF3FC;
    else
        func_0A6000(5, 0xB0000000u, 32, 32, 3, 0);

    D_001F626C = 0;
    func_08F2F8();
    if (func_02A3F0(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A08C8(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A08C8(0);
    }

    switch (D_0022FBE8) {
    case 1:
        func_01ABC0();
        func_01ABE0();
        break;
    case 4:
        func_01AD98();
        func_01B388();
        D_001F6464 = 0;
        ++*(unsigned int *)(D_001F3FAC + 0x13F40);
        D_001EF3F4 = func_08C1B0();
        break;
    case 5:
        func_02C330();
        func_02C940();
        ++*(unsigned int *)(D_001F3FAC + 0x13F40);
        break;
    case 6:
        if (func_0BC280())
            func_01AD98();
        func_08C1C0(D_001EF3F4);
        func_0BB950();
        func_0BBD48();
        break;
    case 7:
        result = func_01B4F8();
        func_01B630();
        break;
    case 8:
        func_01B680();
        func_01B6A8();
        break;
    case 9:
        func_01B6D8();
        func_01B700();
        break;
    case 10:
        func_01ABE8();
        func_01AC98();
        break;
    }

    func_0A5FB8();
    func_029FC0(0);
    func_01A938();
    func_027BB0();
    if (!mode_is(1))
        func_026938();
    return result;
}
