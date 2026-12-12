/* USA LEVEL_01:02CEF8, 564-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 564
 * bytes, 130 of 141 words; first difference +0x4C. No matching credit.
 * Remaining issue: the load of the selected row's second float is scheduled
 * above the stores of the first matrix word and the angle update; retail
 * keeps it after them. Floating-point registers and store order match with
 * the accepted 16-float copy helper of LEVEL_01_01A398.
 * Retried 12 December 2026: nine changes to the row, angle and menu accesses
 * and to the statement order, and -fexceptions, give at most 130 words.
 * Reopen with the first scheduling pass dumps, to show why GCC moves the
 * row load above those stores.
 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float m[16];
    char pad40[0xC0];
    int w100;
    int w104;
} Menu;

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    unsigned char b10;
    char pad11[3];
} Row;

typedef struct {
    Row row[2];
} Set;

extern Menu D_002319B0;
extern Matrix D_00217DC0;
extern Set D_0020D350[];
extern unsigned char D_001F455D;
extern float D_001F4568;

extern int func_0252D8(int a, int b);
extern void func_123F10(Matrix *m, float angle);
extern void func_123E80(Matrix *m, float angle);
extern void func_125128(void *dst, void *a, void *b);

static __inline__ void Copy16(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

void func_02CEF8(void)
{
    Matrix local;
    Matrix rot;

    func_0252D8(D_002319B0.w100, -1);
    D_001F4568 += 0.10000001f;
    Copy16(D_002319B0.m, D_00217DC0.m);
    D_002319B0.m[12] = D_0020D350[D_002319B0.w104].row[D_001F455D].f0;
    D_002319B0.m[13] = D_0020D350[D_002319B0.w104].row[D_001F455D].f4;
    D_002319B0.m[14] = 10.0f;
    local = D_00217DC0;
    local.m[13] = D_0020D350[D_002319B0.w104].row[D_001F455D].fC;
    if (D_0020D350[D_002319B0.w104].row[D_001F455D].b10) {
        func_123F10(&rot, 1.5707964f);
        func_125128(&local, &local, &rot);
    }
    func_123E80(&rot, D_001F4568);
    func_125128(&local, &local, &rot);
    func_125128(&D_002319B0, &local, &D_002319B0);
}
