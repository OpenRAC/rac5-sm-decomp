/* RAC5 role
 * Symbol: func_016BA8
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the display and of the current mode.
 * Evidence: It calls func_0268C0 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x016BA8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x016BA8 */
extern unsigned char D_0014E78D;
extern unsigned int D_0014E77C;
extern int D_001817E8;
extern unsigned char D_001555EC;
extern char *D_0015332C;
extern unsigned char D_001557E4;
extern unsigned int D_0014E774;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_0793A0(int index);
extern void func_10A538(void);
extern void func_0800C8(void);
extern void func_0171D8(void);
extern void func_0171F8(void);
extern void func_0173B0(void);
extern void func_0179A0(void);
extern void func_0268C0(void);
extern void func_026ED0(void);
extern void func_0A9DF8(void);
extern void func_0AA1F0(void);
extern void func_017C48(void);
extern void func_017C98(void);
extern void func_017CC0(void);
extern void func_017CF0(void);
extern void func_017D18(void);
extern void func_017200(void);
extern void func_0172B0(void);
extern void func_094598(void);
extern void func_016F50(void);
extern void func_022540(void);
extern void func_0215C8(void);
extern void func_0945E0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_024988(unsigned int bit);
extern int func_08EF48(int enabled);
extern unsigned int func_07D540(void);
extern int func_0AA728(void);
extern int func_017B10(void);
extern void func_07D550(int value);
extern void func_024558(int value);

static inline int mode_is(int mode)
{
    return D_001817E8 == mode;
}

int func_016BA8(void)
{
    int result = 0;

    D_0014E78D = 0;
    MEMCARD_Test__Fi(func_0793A0(1));
    func_10A538();

    if (D_0014E77C)
        --D_0014E77C;
    else
        func_0945E0(5, 0xB0000000u, 32, 32, 3, 0);

    D_001555EC = 0;
    func_0800C8();
    if (func_024988(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_08EF48(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_08EF48(0);
    }

    switch (D_001817E8) {
    case 1:
        func_0171D8();
        func_0171F8();
        break;
    case 4:
        func_0173B0();
        func_0179A0();
        D_001557E4 = 0;
        ++*(unsigned int *)(D_0015332C + 0x13F40);
        D_0014E774 = func_07D540();
        break;
    case 5:
        func_0268C0();
        func_026ED0();
        ++*(unsigned int *)(D_0015332C + 0x13F40);
        break;
    case 6:
        if (func_0AA728())
            func_0173B0();
        func_07D550(D_0014E774);
        func_0A9DF8();
        func_0AA1F0();
        break;
    case 7:
        result = func_017B10();
        func_017C48();
        break;
    case 8:
        func_017C98();
        func_017CC0();
        break;
    case 9:
        func_017CF0();
        func_017D18();
        break;
    case 10:
        func_017200();
        func_0172B0();
        break;
    }

    func_094598();
    func_024558(0);
    func_016F50();
    func_022540();
    if (!mode_is(1))
        func_0215C8();
    return result;
}
