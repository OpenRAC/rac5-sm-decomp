/* LEVEL_03:0x1950C8 -- looks up the handles of two fixed keys and keeps them in globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00221448;
extern GDE_Sound *D_0022144C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_1950C8(void)
{
    D_00221448 = func_1282D0(0xEE6CCB94u);
    D_0022144C = func_1282D0(0xBEEFE173u);
}
