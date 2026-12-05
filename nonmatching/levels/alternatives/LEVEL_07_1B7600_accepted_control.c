/* USA LEVEL_07.REL at 0x1B7600. Retained nonmatching body.
 * gnu-ee-trial-divpad, gnu-ee-trial assembler. SN links 284 bytes
 * versus 284 retail bytes, with 15 differing words (previously 19).
 * The first difference is +0xC.
 * Reopen: Recover the first-iteration vector loads and the floating-point save order.
 */

extern float sqrtf(float x);
extern float D_0021D810[15];
extern int D_0021D8A0;
extern int D_0021D8A4;

extern void func_1082A8(void);
extern int func_12D068(unsigned int key);

void func_1B7600(void)
{
    float *p;
    float *end;
    func_1082A8();
    for (p = D_0021D810, end = p + 15; p < end; p += 3) {
        float x = p[0];
        float y = p[1];
        float z = p[2];
        float len2 = x*x + y*y + z*z;
        if (!(len2 < 2.384185791015625e-07f)) {
            float inv = 1.0f / sqrtf(len2);
            float scaled_x = p[0] * inv;
            float scaled_y = p[1] * inv;
            float scaled_z = p[2] * inv;
            p[0] = scaled_x;
            p[1] = scaled_y;
            p[2] = scaled_z;
        }
    }
    D_0021D8A0 = func_12D068(0xADF3F0ED);
    D_0021D8A4 = func_12D068(0x430ECAF0);
}
