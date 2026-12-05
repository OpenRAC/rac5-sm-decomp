/* LEVEL_03:0x061848. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00253FD8;
extern GDE_Sound *D_0020D070, *D_0020D074;
extern GDE_Sound *func_1282D0(unsigned int);

void func_061848(void)
{
    D_00253FD8.field44 = 0;
    D_00253FD8.field2c = 0;
    D_00253FD8.field38 = 0;
    D_00253FD8.field3c = 0;
    D_00253FD8.field40 = 0;
    D_00253FD8.field45 = 0;
    D_0020D070 = func_1282D0(0xbc036931U);
    D_0020D074 = func_1282D0(0xa620a9d9U);
}
