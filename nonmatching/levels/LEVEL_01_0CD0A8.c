/*
 * USA LEVEL_01.REL, func_0CD0A8.
 * 472 retail and linked bytes, first difference at +0x48 on the GNU EE trial route.
 * Reopen when the common address lifetime shared by initialization and the final slot update is understood.
 */

typedef struct {
    char pad_00[0xD0];
    unsigned int slot;
} Selection;

typedef struct {
    char pad_00[0x0C];
    unsigned char id;
    char pad_0D[3];
} Slot;

extern int D_0032C118[];
extern Slot D_00214210[];
extern Selection *D_00202C50;
extern int D_00202C54;
extern void *D_0032C2C4;
extern float D_00217DC0[16];
extern float D_0032C280[16];
extern float D_0032C240[16];
extern float D_00202C88[];
extern float D_0032C110;
extern float D_00202C4C;
extern int D_00202C48;

extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern void func_0CD3C0(void);
extern void func_0CD4F8(void);
extern int func_0BA438(int *set, unsigned int index);
extern int func_027408(int kind, int mask);
extern int func_0B99A8(int *set, unsigned int index);
extern void *memset(void *dst, int value, unsigned int size);
extern void func_0CD618(void);
extern void func_0CDE58(void);

void func_0CD0A8(void)
{
    unsigned int i;
    const float one = 1.0f;

    func_0274D0(0x9A, 1, 0);
    func_0CD3C0();
    func_0CD4F8();
    for (i = 0xFB2; i < 0xFB9; i++) {
        unsigned int index = i - 0xFB2;
        Selection *entry = (Selection *)func_0BA438(D_0032C118, index);
        Slot *slot = &D_00214210[entry->slot];

        int id = func_027408(0x9B, 0xFF);

        if (id == slot->id) {
            func_0B99A8(D_0032C118, index);
            D_00202C50 = entry;
            break;
        }
    }

    D_00202C54 = 0;
    D_0032C280[12] = 0.115f;
    D_0032C2C4 = 0;
    D_0032C280[8] = D_00217DC0[8];
    D_0032C280[9] = D_00217DC0[9];
    D_0032C280[11] = D_00217DC0[11];
    D_0032C280[1] = D_00217DC0[1];
    D_0032C280[2] = D_00217DC0[2];
    D_0032C280[3] = D_00217DC0[3];
    D_0032C280[4] = D_00217DC0[4];
    D_0032C280[6] = D_00217DC0[6];
    D_0032C280[7] = D_00217DC0[7];
    D_0032C280[15] = D_00217DC0[15];
    D_0032C280[0] = one;
    D_0032C280[5] = one;
    D_0032C280[10] = one;
    D_0032C280[14] = 0.0f;
    D_0032C280[13] = 0.0f;

    memset(D_0032C240, 0, sizeof(D_0032C240));
    D_00202C4C = one;
    D_0032C110 = D_00202C88[3];
    D_0032C240[0] = one;
    D_0032C240[10] = one;
    D_00202C48 = 0;
    D_0032C240[5] = one;
    func_0CD618();
    func_0CDE58();
}
