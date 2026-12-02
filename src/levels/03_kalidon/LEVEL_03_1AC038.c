/* LEVEL_03:0x1AC038 -- looks up four fixed ids and stores the handles in four consecutive globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_003B2160;
extern GDE_Sound *D_003B2164;
extern GDE_Sound *D_003B2168;
extern GDE_Sound *D_003B216C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_1AC038(void)
{
    D_003B2160 = func_1282D0(0xD0E658AFu);
    D_003B2164 = func_1282D0(0x77F6A2E9u);
    D_003B2168 = func_1282D0(0xB9B8B0DAu);
    D_003B216C = func_1282D0(0x2112B131u);
}
