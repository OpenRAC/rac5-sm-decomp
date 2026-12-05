/* LEVEL_22:0x058AC8. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_0018AD58;
extern GDE_Sound *D_00153D70, *D_00153D74;
extern GDE_Sound *func_100C58(unsigned int);

void func_058AC8(void)
{
    D_0018AD58.field44 = 0;
    D_0018AD58.field2c = 0;
    D_0018AD58.field38 = 0;
    D_0018AD58.field3c = 0;
    D_0018AD58.field40 = 0;
    D_0018AD58.field45 = 0;
    D_00153D70 = func_100C58(0xbc036931U);
    D_00153D74 = func_100C58(0xa620a9d9U);
}
