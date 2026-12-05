/* LEVEL_16:0x0559D0. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_001EB828;
extern GDE_Sound *D_001A2440, *D_001A2444;
extern GDE_Sound *func_106E98(unsigned int);

void func_0559D0(void)
{
    D_001EB828.field44 = 0;
    D_001EB828.field2c = 0;
    D_001EB828.field38 = 0;
    D_001EB828.field3c = 0;
    D_001EB828.field40 = 0;
    D_001EB828.field45 = 0;
    D_001A2440 = func_106E98(0xbc036931U);
    D_001A2444 = func_106E98(0xa620a9d9U);
}
