/* USA LEVEL_07.REL:0x1A1428, retained 208-byte C attempt (2 December 2026); no matching credit.
 * Pinned route: 208 bytes, 7 equal words. Retail copies all sixteen words of
 * the global matrix as single floats, including the two position words it
 * overwrites next; struct assignment gives block moves and element copies drop
 * the dead stores.
 * Reopen with the original matrix type and copy idiom.
 */
extern float D_0022CAC0[];
extern void func_0734A0(float *m, float *a, float *b);
extern float D_003AC808[];
extern float D_00223F30[];
void func_1A1428(float *o, float dy)
{
    float m[16];
    float *p = o + 12;
    float *q = m + 12;
    m[0] = D_0022CAC0[0];
    m[1] = D_0022CAC0[1];
    m[2] = D_0022CAC0[2];
    m[3] = D_0022CAC0[3];
    m[4] = D_0022CAC0[4];
    m[5] = D_0022CAC0[5];
    m[6] = D_0022CAC0[6];
    m[7] = D_0022CAC0[7];
    m[8] = D_0022CAC0[8];
    m[9] = D_0022CAC0[9];
    m[10] = D_0022CAC0[10];
    m[11] = D_0022CAC0[11];
    m[12] = p[0];
    m[13] = D_0022CAC0[13];
    m[14] = D_0022CAC0[14];
    m[15] = D_0022CAC0[15];
    q[1] = p[1];
    q[1] += dy;
    q[2] = p[2];
    func_0734A0(m, D_003AC808, D_00223F30);
}
