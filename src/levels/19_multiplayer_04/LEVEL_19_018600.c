/* RAC5 role
 * Symbol: func_018600
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the multiplayer display and of the current
 *   mode.
 * Evidence: It calls func_029AD0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x018600; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x018600 */
extern unsigned char D_0019C015;
extern unsigned int D_0019C004;
extern int D_001DEA68;
extern unsigned char D_001A541C;
extern char *D_001A2C34;
extern unsigned char D_001A55B4;
extern unsigned int D_0019BFFC;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_0799B0(int index);
extern void func_110468(void);
extern void func_0809B8(void);
extern void func_018C38(void);
extern void func_018CB0(void);
extern void func_018E68(void);
extern void func_019478(void);
extern void func_029AD0(void);
extern void func_02A0E0(void);
extern void func_0AA288(void);
extern void func_0AA770(void);
extern void func_0199A0(void);
extern void func_0199F0(void);
extern void func_019A18(void);
extern void func_019A48(void);
extern void func_019A70(void);
extern void func_018CB8(void);
extern void func_018D68(void);
extern void func_0949B0(void);
extern void func_0189A0(void);
extern void func_025478(void);
extern void func_024010(void);
extern void func_0949F8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0279E0(unsigned int bit);
extern int func_08F420(int enabled);
extern unsigned int func_07DBF0(void);
extern int func_0AAF48(void);
extern int func_019868(void);
extern void func_07DC00(int value);
extern void func_0275C0(int value);

static inline unsigned char IsActive(void)
{
    return D_001DEA68 != 1;
}

int func_018600(void)
{
    int result = 0;

    D_0019C015 = 0;
    MEMCARD_Test__Fi(func_0799B0(1));
    func_110468();

    if (D_0019C004)
        --D_0019C004;
    else
        func_0949F8(5, 0xB0000000u, 32, 32, 3, 0);

    D_001A541C = 0;
    func_0809B8();
    if (func_0279E0(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_08F420(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_08F420(0);
    }

    switch (D_001DEA68) {
    case 1:
        func_018C38();
        func_018CB0();
        break;
    case 4:
        func_018E68();
        func_019478();
        D_001A55B4 = 0;
        ++*(unsigned int *)(D_001A2C34 + 0x13F40);
        D_0019BFFC = func_07DBF0();
        break;
    case 5:
        func_029AD0();
        func_02A0E0();
        ++*(unsigned int *)(D_001A2C34 + 0x13F40);
        break;
    case 6:
        if (func_0AAF48())
            func_018E68();
        func_07DC00(0);
        func_0AA288();
        func_0AA770();
        break;
    case 7:
        result = func_019868();
        func_0199A0();
        break;
    case 8:
        func_0199F0();
        func_019A18();
        break;
    case 9:
        func_019A48();
        func_019A70();
        break;
    case 10:
        func_018CB8();
        func_018D68();
        break;
    }

    func_0949B0();
    func_0275C0(0);
    func_0189A0();
    func_025478();
    if (IsActive())
        func_024010();
    return result;
}
