/* LEVEL_09:0x05FAC0. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_002208D8;
extern GDE_Sound *D_001DE7F0, *D_001DE7F4;
extern GDE_Sound *func_123000(unsigned int);

void func_05FAC0(void)
{
    D_002208D8.field44 = 0;
    D_002208D8.field2c = 0;
    D_002208D8.field38 = 0;
    D_002208D8.field3c = 0;
    D_002208D8.field40 = 0;
    D_002208D8.field45 = 0;
    D_001DE7F0 = func_123000(0xbc036931U);
    D_001DE7F4 = func_123000(0xa620a9d9U);
}
