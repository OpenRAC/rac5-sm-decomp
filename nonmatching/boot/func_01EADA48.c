/* USA boot 16a1bpp single-row YUV callback at 0x01EADA48.
 * The descriptor supplies the start column and a nonnegative pixel count.
 * The four contribution banks follow the plane order selected by blit setup.
 * Each clamp bank has 256 entries before the zero-intensity entry.
 *
 * Pinned GNU EE -O2 -G0 and an isolated SN link give a 388-byte body,
 * with 47 differing words starting at +0x6C. Retry with evidence for
 * the original luma and chroma pointer live ranges in the loop scheduler.
 */

struct YuvBlitState {
    unsigned short *output;
    unsigned short *next_output;
    const unsigned char *luma;
    const unsigned char *next_luma;
    const unsigned char *chroma0;
    const unsigned char *chroma1;
    const unsigned char *alpha;
};

extern struct YuvBlitState S;
extern int *ytable;
extern unsigned int *clamp_r;
extern unsigned int *clamp_g;
extern unsigned int *clamp_b;
extern int YUVTables[4][256];

void func_01EADA48(unsigned int x, int count)
{
    while (count-- != 0) {
        const unsigned char *chroma0 = S.chroma0;
        const unsigned char *luma = S.luma;
        const unsigned char *chroma1 = S.chroma1;
        unsigned int c0 = *chroma0;
        unsigned int c1 = *chroma1;
        int y = ytable[*luma];
        int green = y + (YUVTables[2][c0] + YUVTables[1][c1]);
        int red = y + YUVTables[0][c0];
        int blue = y + YUVTables[3][c1];
        unsigned short r, g, b;
        const unsigned char *alpha;
        unsigned short *output;
        unsigned int alpha_bit;

        ++x;
        S.luma = luma + 1;
        r = clamp_r[red + 256];
        g = clamp_g[green + 256];
        alpha = S.alpha;
        b = clamp_b[blue + 256];
        alpha_bit = (*alpha & 0x80U) << 8;
        output = S.output;
        *output = b | (r | g) | alpha_bit;
        S.alpha = alpha + 1;
        S.output = output + 1;

        if ((x & 1) == 0) {
            S.chroma0 = chroma0 + 1;
            S.chroma1 = chroma1 + 1;
        }
    }
}
