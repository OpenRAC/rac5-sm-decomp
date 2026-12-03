/* USA LEVEL_01.REL:0x104CA8, retained 208-byte C attempt (2 December 2026); no matching credit.
 * Pinned route: 208 bytes, 19 equal words. Retail keeps the source pointer in
 * s2 and the destination in s1 and steps the destination after the call; this
 * source swaps the saved registers.
 * Reopen with the original parameter and cursor variables.
 */
extern int func_121FC8(unsigned char *a0, unsigned char *a1, float f12, float f13, float f14, float f15);
extern int func_121E68(unsigned char *p, float x, float y);

void func_104CA8(unsigned char *dst, unsigned char *src, int count)
{
    unsigned char *end;
    unsigned char *s3;
    unsigned char *s5;
    unsigned char *e;
    float *v;
    unsigned int n;

    v = (float *)(src + 8);
    func_121FC8(dst, dst + 8, v[0], v[1], v[2], v[3]);
    dst += 0x10;
    end = dst + count * 16;
    src += 0x18;
    do {
        e = dst;
        s3 = src + 4;
        s5 = src + 0x40;
        dst += 0x10;
        src += 8;
        n = 0;
        do {
            n++;
            func_121E68(e, *(float *)s3, *(float *)src);
            s3 += 12;
            src += 12;
            e += 8;
        } while (n < 2);
        src = s5;
    } while (dst != end);
}
