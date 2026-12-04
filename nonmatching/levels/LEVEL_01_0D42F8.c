/*
 * USA LEVEL_01.REL, func_0D42F8.
 * 488 retail and linked bytes, first difference at +0x04.
 * Reopen when the layout of the constant template and the row data is recovered.
 */

extern float D_00217DC0[16];
extern float D_0032CCF8[16];
extern float D_0032CCB8[16];
extern int D_0032CD38;
extern void *D_002049B4;
extern int D_002049B0;
extern int D_002049AC;
extern int D_001FCA08;
extern int D_00204968[3][5];
extern unsigned char D_002049B8;

extern int func_0AE658(unsigned int index, int enable);
extern void *memset(void *dst, int value, unsigned int size);
extern void func_0D31A0(void);
extern void func_0D41E8(void *selection);

void func_0D42F8(void)
{
    unsigned int row;
    unsigned int column;

    D_0032CCF8[12] = 0.115f;
    D_0032CD38 = 0;
    D_002049B4 = 0;
    D_0032CCF8[8] = D_00217DC0[8];
    D_0032CCF8[9] = D_00217DC0[9];
    D_0032CCF8[11] = D_00217DC0[11];
    D_0032CCF8[1] = D_00217DC0[1];
    D_0032CCF8[2] = D_00217DC0[2];
    D_0032CCF8[3] = D_00217DC0[3];
    D_0032CCF8[4] = D_00217DC0[4];
    D_0032CCF8[6] = D_00217DC0[6];
    D_0032CCF8[7] = D_00217DC0[7];
    D_0032CCF8[15] = D_00217DC0[15];
    D_0032CCF8[0] = 1.0f;
    D_0032CCF8[10] = 1.0f;
    D_002049B0 = -1;
    D_0032CCF8[5] = 1.0f;
    D_0032CCF8[14] = 0.0f;
    D_0032CCF8[13] = 0.0f;
    D_002049AC = -1;

    if (D_001FCA08 != 0) {
        for (row = 0; row < 3; row++) {
            unsigned int first_entry = 0x45D + 5 * row;

            for (column = 0; column < 5; column++) {
                if (D_001FCA08 == D_00204968[row][column]) {
                    D_002049AC = column;
                    D_002049B0 = row;
                }
                func_0AE658(column + first_entry, 0);
            }
        }
    }

    memset(D_0032CCB8, 0, sizeof(D_0032CCB8));
    D_002049B8 = 0;
    D_0032CCB8[10] = 1.0f;
    D_0032CCB8[0] = 1.0f;
    D_0032CCB8[5] = 1.0f;
    func_0AE658(0x44A, 0);
    func_0D31A0();
    func_0D41E8(0);
}
