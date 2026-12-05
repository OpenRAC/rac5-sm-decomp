/* LEVEL_24:0x05C510. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00205058;
extern GDE_Sound *D_001C5670, *D_001C5674;
extern GDE_Sound *func_11FB68(unsigned int);

void func_05C510(void)
{
    D_00205058.field44 = 0;
    D_00205058.field2c = 0;
    D_00205058.field38 = 0;
    D_00205058.field3c = 0;
    D_00205058.field40 = 0;
    D_00205058.field45 = 0;
    D_001C5670 = func_11FB68(0xbc036931U);
    D_001C5674 = func_11FB68(0xa620a9d9U);
}
