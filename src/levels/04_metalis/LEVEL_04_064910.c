/* LEVEL_04:0x064910. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00253968;
extern GDE_Sound *D_0020DEB0, *D_0020DEB4;
extern GDE_Sound *func_1364E8(unsigned int);

void func_064910(void)
{
    D_00253968.field44 = 0;
    D_00253968.field2c = 0;
    D_00253968.field38 = 0;
    D_00253968.field3c = 0;
    D_00253968.field40 = 0;
    D_00253968.field45 = 0;
    D_0020DEB0 = func_1364E8(0xbc036931U);
    D_0020DEB4 = func_1364E8(0xa620a9d9U);
}
