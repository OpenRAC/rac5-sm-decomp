/* LEVEL_07:0x063BB0. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_0024EA58;
extern GDE_Sound *D_00208CF0, *D_00208CF4;
extern GDE_Sound *func_12D068(unsigned int);

void func_063BB0(void)
{
    D_0024EA58.field44 = 0;
    D_0024EA58.field2c = 0;
    D_0024EA58.field38 = 0;
    D_0024EA58.field3c = 0;
    D_0024EA58.field40 = 0;
    D_0024EA58.field45 = 0;
    D_00208CF0 = func_12D068(0xbc036931U);
    D_00208CF4 = func_12D068(0xa620a9d9U);
}
