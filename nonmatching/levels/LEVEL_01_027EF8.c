/*
 * USA LEVEL_01:0x027EF8. Registered as the challenge award callback.
 *
 * The pinned GNU EE route reproduces 104 bytes at 14 of 15 reviewed
 * placements. LEVEL_24 differs at +0x40 in the timer call. Recheck this
 * binding with a shared int timer contract and review the callback ABI.
 */

struct AwardPlayer {
    char pad_0000[0xFC8];
    unsigned int index;
};

struct AwardState {
    char pad_0000[0x1C74];
    unsigned int total;
};

extern struct AwardPlayer D_00235140;
extern struct AwardState *D_001F3FAC;

extern int func_028BD8(void);
extern void func_0B72D8(int value);

int func_027EF8(int amount)
{
    if (D_00235140.index >= (unsigned int)func_028BD8())
        return 0;

    D_001F3FAC->total += amount;
    func_0B72D8(0x5A);
    return 1;
}
