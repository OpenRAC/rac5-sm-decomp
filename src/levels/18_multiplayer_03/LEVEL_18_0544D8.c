/* LEVEL_18:0x0544D8. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_001EBBA8;
extern GDE_Sound *D_001A38C0, *D_001A38C4;
extern GDE_Sound *func_105B48(unsigned int);

void func_0544D8(void)
{
    D_001EBBA8.field44 = 0;
    D_001EBBA8.field2c = 0;
    D_001EBBA8.field38 = 0;
    D_001EBBA8.field3c = 0;
    D_001EBBA8.field40 = 0;
    D_001EBBA8.field45 = 0;
    D_001A38C0 = func_105B48(0xbc036931U);
    D_001A38C4 = func_105B48(0xa620a9d9U);
}
