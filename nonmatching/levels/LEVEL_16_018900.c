/* LEVEL_16:0x018900, 588 bytes. Runs one display update and dispatches the current mode. */
extern unsigned char D_0019AE95;
extern unsigned int D_0019AE84;
extern int D_001DE8E8;
extern unsigned char D_001A429C;
extern char *D_001A1AB4;
extern unsigned char D_001A4434;
extern unsigned int D_0019AE7C;
extern void MEMCARD_Test__Fi(int value);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char enabled);
extern int func_0794C8(int index);
extern void func_10FDC8(void);
extern void func_080508(void);
extern void func_018F38(void);
extern void func_018FB0(void);
extern void func_019168(void);
extern void func_019778(void);
extern void func_029D28(void);
extern void func_02A338(void);
extern void func_0AA9B0(void);
extern void func_0AAE98(void);
extern void func_019CA0(void);
extern void func_019CF0(void);
extern void func_019D18(void);
extern void func_019D48(void);
extern void func_019D70(void);
extern void func_018FB8(void);
extern void func_019068(void);
extern void func_095120(void);
extern void func_018CA0(void);
extern void func_0258D0(void);
extern void func_0243D0(void);
extern void func_095168(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_027E38(unsigned int bit);
extern void func_08FB88(unsigned char enabled);
extern unsigned int func_07D740(void);
extern int func_0AB670(void);
extern int func_019B68(void);
extern void func_07D750(int value);
extern void func_027A18(int value);

int func_018900(void)
{
    int result = 0;

    D_0019AE95 = 0;
    MEMCARD_Test__Fi(func_0794C8(1));
    func_10FDC8();

    if (D_0019AE84)
        --D_0019AE84;
    else
        func_095168(5, 0xB0000000u, 32, 32, 3, 0);

    D_001A429C = 0;
    func_080508();
    if (func_027E38(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        func_08FB88(1);
    } else {
        SetMirroring__Q34scee3Psp3Gumb(0);
        func_08FB88(0);
    }

    switch (D_001DE8E8) {
    case 1:
        func_018F38();
        func_018FB0();
        break;
    case 4:
        func_019168();
        func_019778();
        D_001A4434 = 0;
        ++*(unsigned int *)(D_001A1AB4 + 0x13F40);
        D_0019AE7C = func_07D740();
        break;
    case 5:
        func_029D28();
        func_02A338();
        ++*(unsigned int *)(D_001A1AB4 + 0x13F40);
        break;
    case 6:
        if (func_0AB670())
            func_019168();
        func_07D750(0);
        func_0AA9B0();
        func_0AAE98();
        break;
    case 7:
        result = func_019B68();
        func_019CA0();
        break;
    case 8:
        func_019CF0();
        func_019D18();
        break;
    case 9:
        func_019D48();
        func_019D70();
        break;
    case 10:
        func_018FB8();
        func_019068();
        break;
    }

    func_095120();
    func_027A18(0);
    func_018CA0();
    func_0258D0();
    if (D_001DE8E8 != 1)
        func_0243D0();
    return result;
}

/* The pinned GNU EE link reproduces the 40-byte table in levels 16
   through 20. With per-level call and data addresses, each 588-byte body
   differs in three words starting at +0x21C, the final full-width mode test.
   Reopen with a compiler lowering that preserves the reload and that test,
   and with resolver controls for the remaining calls and data. */
