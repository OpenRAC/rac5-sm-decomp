/* LEVEL_08:0x0686E8. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_002883E8;
extern GDE_Sound *D_0023D8B0, *D_0023D8B4;
extern GDE_Sound *func_13B5A0(unsigned int);

void func_0686E8(void)
{
    D_002883E8.field44 = 0;
    D_002883E8.field2c = 0;
    D_002883E8.field38 = 0;
    D_002883E8.field3c = 0;
    D_002883E8.field40 = 0;
    D_002883E8.field45 = 0;
    D_0023D8B0 = func_13B5A0(0xbc036931U);
    D_0023D8B4 = func_13B5A0(0xa620a9d9U);
}
