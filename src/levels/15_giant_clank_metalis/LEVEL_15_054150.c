/* LEVEL_15:0x054150. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00181288;
extern GDE_Sound *D_00149670, *D_00149674;
extern GDE_Sound *func_0EDE90(unsigned int);

void func_054150(void)
{
    D_00181288.field44 = 0;
    D_00181288.field2c = 0;
    D_00181288.field38 = 0;
    D_00181288.field3c = 0;
    D_00181288.field40 = 0;
    D_00181288.field45 = 0;
    D_00149670 = func_0EDE90(0xbc036931U);
    D_00149674 = func_0EDE90(0xa620a9d9U);
}
