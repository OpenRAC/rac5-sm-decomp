/*
 * USA boot 0x01EADBD0 through 0x01EADDE8. The 16-bit alpha format's
 * two-row scalar callback returns the horizontal position after conversion.
 *
 * Pinned GNU EE -O2 -G0 and the SN linker produce 536 bytes with
 * 80 differing words. The first difference is at +0x0c in entry scheduling.
 * Reopen with evidence for the original table-subarray address lifetimes.
 */

/* Clamp tables are filled as words. This converter reads their low halves. */
typedef union {
    unsigned int color;
    unsigned short pixel;
} YuvClampEntry;

/* This callback uses the first eight cursors in the boot state S. */
typedef struct {
    unsigned short *dest0;
    unsigned short *dest1;
    const unsigned char *luma0;
    const unsigned char *luma1;
    const unsigned char *chroma0;
    const unsigned char *chroma1;
    const unsigned char *alpha0;
    const unsigned char *alpha1;
} YuvCursors;

extern YuvCursors S;
extern int YUVTables[4][256];
extern int *ytable;
extern YuvClampEntry *clamp_r;
extern YuvClampEntry *clamp_g;
extern YuvClampEntry *clamp_b;

unsigned int func_01EADBD0(unsigned int count, unsigned int column)
{
    /* The dispatcher supplies a nonzero count. Retail enters unconditionally. */
    do {
        const unsigned char *chroma0 = S.chroma0;
        const unsigned char *luma0 = S.luma0;
        const unsigned char *chroma1 = S.chroma1;
        unsigned int u = *chroma0;
        unsigned int y0 = *luma0;
        unsigned int v = *chroma1;
        int red = YUVTables[0][u];
        int green = YUVTables[2][u] + YUVTables[1][v];
        int blue = YUVTables[3][v];
        int luma = ytable[y0];
        unsigned short rgb;
        const unsigned char *alpha;
        unsigned short *dest0;
        unsigned short *dest1;
        unsigned int y1;

        ++column;
        S.luma0 = luma0 + 1;
        rgb = (clamp_r + 256)[luma + red].pixel |
              (clamp_g + 256)[luma + green].pixel |
              (clamp_b + 256)[luma + blue].pixel;
        alpha = S.alpha0;
        dest0 = S.dest0;
        *dest0++ = rgb | ((*alpha & 0x80) << 8);
        S.alpha0 = alpha + 1;

        y1 = *S.luma1++;
        luma = ytable[y1];
        alpha = S.alpha1;
        rgb = (clamp_r + 256)[luma + red].pixel |
              (clamp_g + 256)[luma + green].pixel |
              (clamp_b + 256)[luma + blue].pixel;
        dest1 = S.dest1;
        *dest1++ = rgb | ((*alpha & 0x80) << 8);
        S.alpha1 = alpha + 1;
        S.dest0 = dest0;
        S.dest1 = dest1;
        if ((column & 1) == 0) {
            S.chroma0 = chroma0 + 1;
            S.chroma1 = chroma1 + 1;
        }
    } while (--count != 0);

    return column;
}
