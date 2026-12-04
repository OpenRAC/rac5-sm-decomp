/*
 * Explicit luma cursor update for the 32-bit YUV scanline blit.
 * USA boot 0x01EAD118, pinned -O2 -G0: 308 bytes, 38 differing words,
 * first at +0x5c. Moving the update out of the lookup changes the
 * schedule further down the loop without resolving the first difference.
 */
struct YuvBlitState {
    unsigned char *output;
    unsigned char *next_output;
    const unsigned char *luma;
    const unsigned char *next_luma;
    const unsigned char *chroma_first;
    const unsigned char *chroma_second;
};

extern struct YuvBlitState S;
extern int YUVTables[4][256];
extern const unsigned int **clamp_ytable;

void func_01EAD118(unsigned int x, int width)
{
    while (width--) {
        const unsigned char *first_chroma = S.chroma_first;
        const unsigned char *second_chroma = S.chroma_second;
        unsigned int first = *first_chroma;
        unsigned int second = *second_chroma;
        const unsigned char *luma = S.luma;
        const unsigned int *clamp = clamp_ytable[*luma];
        unsigned int low = clamp[YUVTables[0][first]];
        unsigned int middle = clamp[YUVTables[2][first] + YUVTables[1][second]];
        unsigned int high = clamp[YUVTables[3][second]];
        unsigned char *output = S.output;

        S.luma = luma + 1;
        S.output += sizeof(unsigned int);
        *(unsigned int *)output = (high << 16) | (middle << 8) | low;
        if ((++x & 1) == 0) {
            S.chroma_first = first_chroma + 1;
            S.chroma_second = second_chroma + 1;
        }
    }
}
