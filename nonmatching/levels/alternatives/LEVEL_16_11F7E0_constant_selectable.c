typedef struct {
    char pad_00[4];
    signed char present;
    char pad_05[0x5F3];
} PlayerSlot;

typedef struct {
    char pad_00[0x30];
    int w30;
    char pad_34[4];
    int w38;
    unsigned char b3C;
    char pad_3D[0x8F];
    unsigned char bCC;
} TextState;

typedef struct {
    char pad_00[0x2C];
    TextState *text;
    char pad_30[0x1C];
    unsigned char b4C;
    unsigned char b4D;
} TextRecord;

extern PlayerSlot *D_001A1AB8;
extern unsigned char D_002E16C0[][32];

extern int func_0A8AC8(unsigned char *record, unsigned char a, unsigned char b);
extern int func_09F658(unsigned short *src, unsigned char *dst, int srcn, unsigned int dstmax);
extern void func_11F500(int slot);
extern int func_0A9290(int a, int b, int c, int d, int e, int f, int g, int h, int i);

int func_11F7E0(int slot, void *argument)
{
    TextRecord *record = argument;
    unsigned short empty_name[256];
    unsigned char *name;
    TextState *text;

    if (slot >= 2) {
        return 0;
    }

    if (!D_001A1AB8[slot].present) {
        return 1;
    }

    func_0A8AC8((unsigned char *)record, 1, 1);
    text = record->text;
    name = D_002E16C0[slot];
    empty_name[0] = 0;
    func_09F658(empty_name, name, 0x200, 0x20);
    func_0A9290((int)record, (int)name, (int)func_11F500, slot, 0, 0, 1, 0, -1);
    text->bCC = 1;
    text->w38 = 0x104;
    text->w30 = 0x6EA;
    text->b3C = 0;
    return 1;
}
