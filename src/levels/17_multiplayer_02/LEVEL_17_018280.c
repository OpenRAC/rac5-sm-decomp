/* RAC5 role
 * Symbol: func_018280
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the multiplayer display and of the current
 *   mode.
 * Evidence: It calls func_0296A8 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x018280; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x018280 */
extern unsigned char D_0018E495;
extern unsigned int D_0018E484;
extern int D_001CFBE8;
extern unsigned char D_0019789C;
extern char *D_001950B4;
extern unsigned char D_00197A34;
extern unsigned int D_0018E47C;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_079F40(int index);
extern void func_10F340(void);
extern void func_080F48(void);
extern void func_0188B8(void);
extern void func_018930(void);
extern void func_018AE8(void);
extern void func_0190F8(void);
extern void func_0296A8(void);
extern void func_029CB8(void);
extern void func_0A9EF0(void);
extern void func_0AA3D8(void);
extern void func_019620(void);
extern void func_019670(void);
extern void func_019698(void);
extern void func_0196C8(void);
extern void func_0196F0(void);
extern void func_018938(void);
extern void func_0189E8(void);
extern void func_094618(void);
extern void func_018620(void);
extern void func_025250(void);
extern void func_023D50(void);
extern void func_094660(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0277B8(unsigned int bit);
extern int func_08F080(int enabled);
extern unsigned int func_07E180(void);
extern int func_0AABB0(void);
extern int func_0194E8(void);
extern void func_07E190(int value);
extern void func_027398(int value);

static inline unsigned char IsActive(void)
{
    return D_001CFBE8 != 1;
}

int func_018280(void)
{
    int result = 0;

    D_0018E495 = 0;
    MEMCARD_Test__Fi(func_079F40(1));
    func_10F340();

    if (D_0018E484)
        --D_0018E484;
    else
        func_094660(5, 0xB0000000u, 32, 32, 3, 0);

    D_0019789C = 0;
    func_080F48();
    if (func_0277B8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_08F080(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_08F080(0);
    }

    switch (D_001CFBE8) {
    case 1:
        func_0188B8();
        func_018930();
        break;
    case 4:
        func_018AE8();
        func_0190F8();
        D_00197A34 = 0;
        ++*(unsigned int *)(D_001950B4 + 0x13F40);
        D_0018E47C = func_07E180();
        break;
    case 5:
        func_0296A8();
        func_029CB8();
        ++*(unsigned int *)(D_001950B4 + 0x13F40);
        break;
    case 6:
        if (func_0AABB0())
            func_018AE8();
        func_07E190(0);
        func_0A9EF0();
        func_0AA3D8();
        break;
    case 7:
        result = func_0194E8();
        func_019620();
        break;
    case 8:
        func_019670();
        func_019698();
        break;
    case 9:
        func_0196C8();
        func_0196F0();
        break;
    case 10:
        func_018938();
        func_0189E8();
        break;
    }

    func_094618();
    func_027398(0);
    func_018620();
    func_025250();
    if (IsActive())
        func_023D50();
    return result;
}
