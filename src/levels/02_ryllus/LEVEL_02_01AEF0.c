/* RAC5 role
 * Symbol: func_01AEF0
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_02CAF0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x01AEF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x01AEF0 */
extern unsigned char D_0020408D;
extern unsigned int D_0020407C;
extern int D_002470E8;
extern unsigned char D_0020B22C;
extern char *D_00208C2C;
extern unsigned char D_0020B424;
extern unsigned int D_00204074;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_08E8B8(int index);
extern void func_139418(void);
extern void func_0959C8(void);
extern void func_01B520(void);
extern void func_01B540(void);
extern void func_01B6F8(void);
extern void func_01BCE8(void);
extern void func_02CAF0(void);
extern void func_02D100(void);
extern void func_0C2260(void);
extern void func_0C2658(void);
extern void func_01BF90(void);
extern void func_01BFE0(void);
extern void func_01C008(void);
extern void func_01C038(void);
extern void func_01C060(void);
extern void func_01B548(void);
extern void func_01B5F8(void);
extern void func_0AC8C8(void);
extern void func_01B298(void);
extern void func_028398(void);
extern void func_027210(void);
extern void func_0AC910(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_02ABB8(unsigned int bit);
extern int func_0A71E0(int enabled);
extern unsigned int func_092A58(void);
extern int func_0C2B90(void);
extern int func_01BE58(void);
extern void func_092A68(int value);
extern void func_02A788(int value);

static inline int mode_is(int mode)
{
    return D_002470E8 == mode;
}

int func_01AEF0(void)
{
    int result = 0;

    D_0020408D = 0;
    MEMCARD_Test__Fi(func_08E8B8(1));
    func_139418();

    if (D_0020407C)
        --D_0020407C;
    else
        func_0AC910(5, 0xB0000000u, 32, 32, 3, 0);

    D_0020B22C = 0;
    func_0959C8();
    if (func_02ABB8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_0A71E0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_0A71E0(0);
    }

    switch (D_002470E8) {
    case 1:
        func_01B520();
        func_01B540();
        break;
    case 4:
        func_01B6F8();
        func_01BCE8();
        D_0020B424 = 0;
        ++*(unsigned int *)(D_00208C2C + 0x13F40);
        D_00204074 = func_092A58();
        break;
    case 5:
        func_02CAF0();
        func_02D100();
        ++*(unsigned int *)(D_00208C2C + 0x13F40);
        break;
    case 6:
        if (func_0C2B90())
            func_01B6F8();
        func_092A68(D_00204074);
        func_0C2260();
        func_0C2658();
        break;
    case 7:
        result = func_01BE58();
        func_01BF90();
        break;
    case 8:
        func_01BFE0();
        func_01C008();
        break;
    case 9:
        func_01C038();
        func_01C060();
        break;
    case 10:
        func_01B548();
        func_01B5F8();
        break;
    }

    func_0AC8C8();
    func_02A788(0);
    func_01B298();
    func_028398();
    if (!mode_is(1))
        func_027210();
    return result;
}
