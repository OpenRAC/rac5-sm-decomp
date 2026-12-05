/* LEVEL_05:0x060B28. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00224E58;
extern GDE_Sound *D_001E3D70, *D_001E3D74;
extern GDE_Sound *func_1259E0(unsigned int);

void func_060B28(void)
{
    D_00224E58.field44 = 0;
    D_00224E58.field2c = 0;
    D_00224E58.field38 = 0;
    D_00224E58.field3c = 0;
    D_00224E58.field40 = 0;
    D_00224E58.field45 = 0;
    D_001E3D70 = func_1259E0(0xbc036931U);
    D_001E3D74 = func_1259E0(0xa620a9d9U);
}
