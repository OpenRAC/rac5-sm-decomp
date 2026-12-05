/* LEVEL_20:0x04EFF8. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00143158;
extern GDE_Sound *D_00104B20, *D_00104B24;
extern GDE_Sound *func_0DEBE0(unsigned int);

void func_04EFF8(void)
{
    D_00143158.field44 = 0;
    D_00143158.field2c = 0;
    D_00143158.field38 = 0;
    D_00143158.field3c = 0;
    D_00143158.field40 = 0;
    D_00143158.field45 = 0;
    D_00104B20 = func_0DEBE0(0xbc036931U);
    D_00104B24 = func_0DEBE0(0xa620a9d9U);
}
