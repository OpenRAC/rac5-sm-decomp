/* LEVEL_23:0x05C678. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_002065D8;
extern GDE_Sound *D_001C7DF0, *D_001C7DF4;
extern GDE_Sound *func_11AEE0(unsigned int);

void func_05C678(void)
{
    D_002065D8.field44 = 0;
    D_002065D8.field2c = 0;
    D_002065D8.field38 = 0;
    D_002065D8.field3c = 0;
    D_002065D8.field40 = 0;
    D_002065D8.field45 = 0;
    D_001C7DF0 = func_11AEE0(0xbc036931U);
    D_001C7DF4 = func_11AEE0(0xa620a9d9U);
}
