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
