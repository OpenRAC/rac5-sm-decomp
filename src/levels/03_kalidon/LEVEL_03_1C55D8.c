/* LEVEL_03:0x1C55D8 -- looks up seven records by fixed keys and keeps their handles in a global table. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_003B3440[7];
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_1C55D8(void)
{
    D_003B3440[0] = func_1282D0(0xd578a1beu);
    D_003B3440[1] = func_1282D0(0x337fc894u);
    D_003B3440[2] = func_1282D0(0x1451ca24u);
    D_003B3440[3] = func_1282D0(0x6808498bu);
    D_003B3440[4] = func_1282D0(0x9e77d24bu);
    D_003B3440[5] = func_1282D0(0x49ea7f26u);
    D_003B3440[6] = func_1282D0(0x2c2703e1u);
}
