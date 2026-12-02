/* USA LEVEL_05 0x187F98, pinned / gnu-ee-trial, -O2 -G0.
 * 336/336 linked bytes and 32 differing words, first at +0x90.
 * Resolve the resource return types and recover the matrix copy schedule. */

extern unsigned int D_00283C80[];
extern unsigned int D_001F77F4;
extern int D_001F77B0;
extern int D_001F77F0;
extern int D_001F775C;
extern int D_001F7760;
extern const float D_00206CC0[16];
extern float D_0038E370[16];

extern int func_1014B0(unsigned int id);
extern int func_0F5BF8(unsigned int id);
extern void func_095AE0(int first, int second, int third);
extern int func_1259E0(unsigned int id);

void func_187F98(void)
{
    const unsigned int *keys = D_00283C80;

    D_001F77F4 = (D_001F77F4 & 0xF800FFFFU) | (keys[7] << 16);
    D_001F77B0 = func_1014B0((keys[95] << 16) | 0x580070D9U);
    D_001F77F0 = func_0F5BF8((keys[50] << 16) | 0xA0003201U);
    func_095AE0(0, 0x80000, 0);

    D_0038E370[0] = D_00206CC0[0];
    D_0038E370[15] = D_00206CC0[15];
    D_0038E370[8] = D_00206CC0[8];
    D_0038E370[9] = D_00206CC0[9];
    D_0038E370[10] = D_00206CC0[10];
    D_0038E370[11] = D_00206CC0[11];
    D_0038E370[1] = D_00206CC0[1];
    D_0038E370[2] = D_00206CC0[2];
    D_0038E370[3] = D_00206CC0[3];
    D_0038E370[4] = D_00206CC0[4];
    D_0038E370[5] = D_00206CC0[5];
    D_0038E370[6] = D_00206CC0[6];
    D_0038E370[7] = D_00206CC0[7];
    D_0038E370[12] = D_00206CC0[12];
    D_0038E370[13] = D_00206CC0[13];
    D_0038E370[14] = D_00206CC0[14];

    D_001F775C = func_1259E0(0xD147682BU);
    D_001F7760 = func_1259E0(0x184F0ED6U);
}
