/* LEVEL_10:0x061C88. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00242558;
extern GDE_Sound *D_001FD9F0, *D_001FD9F4;
extern GDE_Sound *func_127EC8(unsigned int);

void func_061C88(void)
{
    D_00242558.field44 = 0;
    D_00242558.field2c = 0;
    D_00242558.field38 = 0;
    D_00242558.field3c = 0;
    D_00242558.field40 = 0;
    D_00242558.field45 = 0;
    D_001FD9F0 = func_127EC8(0xbc036931U);
    D_001FD9F4 = func_127EC8(0xa620a9d9U);
}
