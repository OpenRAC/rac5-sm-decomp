/* LEVEL_02:0x067E78. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00250668;
extern GDE_Sound *D_002099B0, *D_002099B4;
extern GDE_Sound *func_130418(unsigned int);

void func_067E78(void)
{
    D_00250668.field44 = 0;
    D_00250668.field2c = 0;
    D_00250668.field38 = 0;
    D_00250668.field3c = 0;
    D_00250668.field40 = 0;
    D_00250668.field45 = 0;
    D_002099B0 = func_130418(0xbc036931U);
    D_002099B4 = func_130418(0xa620a9d9U);
}
