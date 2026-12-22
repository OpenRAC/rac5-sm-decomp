/* RAC5 role
 * Symbol: func_019980
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02B190 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x019980; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x019980 */
extern unsigned char D_001D920D;
extern unsigned int D_001D91FC;
extern int D_00217368;
extern unsigned char D_001E006C;
extern char *D_001DDDAC;
extern unsigned char D_001E0264;
extern unsigned int D_001D91F4;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_084940(int index);
extern void func_12C000(void);
extern void func_08BA50(void);
extern void func_019FB0(void);
extern void func_019FD0(void);
extern void func_01A188(void);
extern void func_01A778(void);
extern void func_02B190(void);
extern void func_02B7A0(void);
extern void func_0B8C00(void);
extern void func_0B8FF8(void);
extern void func_01AA20(void);
extern void func_01AA70(void);
extern void func_01AA98(void);
extern void func_01AAC8(void);
extern void func_01AAF0(void);
extern void func_019FD8(void);
extern void func_01A088(void);
extern void func_0A3268(void);
extern void func_019D28(void);
extern void func_026BB8(void);
extern void func_025BA8(void);
extern void func_0A32B0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_029258(unsigned int bit);
extern int func_09DB80(int enabled);
extern unsigned int func_088AE0(void);
extern int func_0B9530(void);
extern int func_01A8E8(void);
extern void func_088AF0(int value);
extern void func_028E28(int value);

static inline int mode_is(int mode)
{
    return D_00217368 == mode;
}

int func_019980(void)
{
    int result = 0;

    D_001D920D = 0;
    MEMCARD_Test__Fi(func_084940(1));
    func_12C000();

    if (D_001D91FC)
        --D_001D91FC;
    else
        func_0A32B0(5, 0xB0000000u, 32, 32, 3, 0);

    D_001E006C = 0;
    func_08BA50();
    if (func_029258(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_09DB80(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_09DB80(0);
    }

    switch (D_00217368) {
    case 1:
        func_019FB0();
        func_019FD0();
        break;
    case 4:
        func_01A188();
        func_01A778();
        D_001E0264 = 0;
        ++*(unsigned int *)(D_001DDDAC + 0x13F40);
        D_001D91F4 = func_088AE0();
        break;
    case 5:
        func_02B190();
        func_02B7A0();
        ++*(unsigned int *)(D_001DDDAC + 0x13F40);
        break;
    case 6:
        if (func_0B9530())
            func_01A188();
        func_088AF0(D_001D91F4);
        func_0B8C00();
        func_0B8FF8();
        break;
    case 7:
        result = func_01A8E8();
        func_01AA20();
        break;
    case 8:
        func_01AA70();
        func_01AA98();
        break;
    case 9:
        func_01AAC8();
        func_01AAF0();
        break;
    case 10:
        func_019FD8();
        func_01A088();
        break;
    }

    func_0A3268();
    func_028E28(0);
    func_019D28();
    func_026BB8();
    if (!mode_is(1))
        func_025BA8();
    return result;
}
