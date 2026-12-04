/* Scalar two-row callback for the USA 16-bit YUV blit at 0x01EAD860.
 * Isolated pinned GNU EE -O2 -G0 and SN link: 488 bytes, 28 differing
 * words, first at +0x5C. Revisit the first luma cursor's live range and
 * the interleaved chroma lookups when a measured source or compiler lead
 * explains their load scheduling.
 */
/* The cursor fields are the prefix of the shared blit state. */
struct YuvBlitCursors {
    unsigned short *dst0;
    unsigned short *dst1;
    const unsigned char *y0;
    const unsigned char *y1;
    const unsigned char *cb;
    const unsigned char *cr;
};

union YuvClampEntry {
    unsigned int word;
    unsigned short pixel;
};

enum {
    CB_OFFSET,
    GREEN_FROM_CR,
    GREEN_FROM_CB,
    CR_OFFSET,
    CLAMP_BIAS = 256
};

extern struct YuvBlitCursors S;
extern int *ytable;
extern union YuvClampEntry *clamp_r;
extern union YuvClampEntry *clamp_g;
extern union YuvClampEntry *clamp_b;
extern int YUVTables[4][256];

unsigned int func_01EAD860(unsigned int count, unsigned int column)
{
    do {
        const unsigned char *cb = S.cb;
        const unsigned char *cr = S.cr;
        unsigned int cb_sample = *cb;
        unsigned int cr_sample = *cr;
        int green = YUVTables[GREEN_FROM_CB][cb_sample] + YUVTables[GREEN_FROM_CR][cr_sample];
        int cb_offset = YUVTables[CB_OFFSET][cb_sample];
        int cr_offset = YUVTables[CR_OFFSET][cr_sample];
        int luma = ytable[*S.y0];
        unsigned short *dst0;
        unsigned short *dst1;

        ++S.y0;
        ++column;
        dst0 = S.dst0;
        dst1 = S.dst1;
        *dst0 = clamp_r[luma + cb_offset + CLAMP_BIAS].pixel
              | clamp_g[luma + green + CLAMP_BIAS].pixel
              | clamp_b[luma + cr_offset + CLAMP_BIAS].pixel;

        luma = ytable[*S.y1];
        ++S.y1;
        *dst1 = clamp_r[luma + cb_offset + CLAMP_BIAS].pixel
              | clamp_g[luma + green + CLAMP_BIAS].pixel
              | clamp_b[luma + cr_offset + CLAMP_BIAS].pixel;

        S.dst0 = dst0 + 1;
        S.dst1 = dst1 + 1;
        if ((column & 1) == 0) {
            S.cb = cb + 1;
            S.cr = cr + 1;
        }
    } while (--count != 0);

    return column;
}
