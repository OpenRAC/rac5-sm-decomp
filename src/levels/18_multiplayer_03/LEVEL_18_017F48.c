/* RAC5 role
 * Symbol: func_017F48
 * Name: UpdateDisplayAndMode
 * Kind: inferred
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Runs one update of the multiplayer display and of the current
 *   mode.
 * Evidence: It calls func_0292D8 (UpdateItemUpgradeScreen). Its case table
 *   has 10 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x017F48; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x017F48 */
extern unsigned char D_0019C315;
extern unsigned int D_0019C304;
extern int D_001DEC68;
extern unsigned char D_001A571C;
extern char *D_001A2F34;
extern unsigned char D_001A58B4;
extern unsigned int D_0019C2FC;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_078E48(int index);
extern void func_10EA78(void);
extern void func_07FE50(void);
extern void func_018580(void);
extern void func_0185F8(void);
extern void func_0187B0(void);
extern void func_018DC0(void);
extern void func_0292D8(void);
extern void func_0298E8(void);
extern void func_0A9988(void);
extern void func_0A9E70(void);
extern void func_0192E8(void);
extern void func_019338(void);
extern void func_019360(void);
extern void func_019390(void);
extern void func_0193B8(void);
extern void func_018600(void);
extern void func_0186B0(void);
extern void func_094130(void);
extern void func_0182E8(void);
extern void func_024E80(void);
extern void func_023A18(void);
extern void func_094178(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0273E8(unsigned int bit);
extern int func_08EBA0(int enabled);
extern unsigned int func_07D088(void);
extern int func_0AA648(void);
extern int func_0191B0(void);
extern void func_07D098(int value);
extern void func_026FC8(int value);

static inline unsigned char IsActive(void)
{
    return D_001DEC68 != 1;
}

int func_017F48(void)
{
    int result = 0;

    D_0019C315 = 0;
    MEMCARD_Test__Fi(func_078E48(1));
    func_10EA78();

    if (D_0019C304)
        --D_0019C304;
    else
        func_094178(5, 0xB0000000u, 32, 32, 3, 0);

    D_001A571C = 0;
    func_07FE50();
    if (func_0273E8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_08EBA0(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_08EBA0(0);
    }

    switch (D_001DEC68) {
    case 1:
        func_018580();
        func_0185F8();
        break;
    case 4:
        func_0187B0();
        func_018DC0();
        D_001A58B4 = 0;
        ++*(unsigned int *)(D_001A2F34 + 0x13F40);
        D_0019C2FC = func_07D088();
        break;
    case 5:
        func_0292D8();
        func_0298E8();
        ++*(unsigned int *)(D_001A2F34 + 0x13F40);
        break;
    case 6:
        if (func_0AA648())
            func_0187B0();
        func_07D098(0);
        func_0A9988();
        func_0A9E70();
        break;
    case 7:
        result = func_0191B0();
        func_0192E8();
        break;
    case 8:
        func_019338();
        func_019360();
        break;
    case 9:
        func_019390();
        func_0193B8();
        break;
    case 10:
        func_018600();
        func_0186B0();
        break;
    }

    func_094130();
    func_026FC8(0);
    func_0182E8();
    func_024E80();
    if (IsActive())
        func_023A18();
    return result;
}
