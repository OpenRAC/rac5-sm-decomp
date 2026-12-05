/* LEVEL_17:0x055400. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_001DCB28;
extern GDE_Sound *D_00195A40, *D_00195A44;
extern GDE_Sound *func_106410(unsigned int);

void func_055400(void)
{
    D_001DCB28.field44 = 0;
    D_001DCB28.field2c = 0;
    D_001DCB28.field38 = 0;
    D_001DCB28.field3c = 0;
    D_001DCB28.field40 = 0;
    D_001DCB28.field45 = 0;
    D_00195A40 = func_106410(0xbc036931U);
    D_00195A44 = func_106410(0xa620a9d9U);
}
