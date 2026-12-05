/* LEVEL_19:0x054E30. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_001EB9A8;
extern GDE_Sound *D_001A35C0, *D_001A35C4;
extern GDE_Sound *func_107538(unsigned int);

void func_054E30(void)
{
    D_001EB9A8.field44 = 0;
    D_001EB9A8.field2c = 0;
    D_001EB9A8.field38 = 0;
    D_001EB9A8.field3c = 0;
    D_001EB9A8.field40 = 0;
    D_001EB9A8.field45 = 0;
    D_001A35C0 = func_107538(0xbc036931U);
    D_001A35C4 = func_107538(0xa620a9d9U);
}
