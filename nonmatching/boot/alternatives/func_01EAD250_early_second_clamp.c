/*
 * USA boot 0x01EAD250. Resolve the second row's luma lookup before updating
 * the output and luma cursors. Pinned GNU -O2 -G0 and SN link produce 392
 * bytes with 47 differing words, first at +0x0C. Compare the second clamp
 * lookup's live range with the deferred lookup in the retained source.
 */
extern struct YuvScalarState {
    unsigned int *destination[2];
    const unsigned char *luma[2];
    const unsigned char *chroma_u;
    const unsigned char *chroma_v;
} S;

extern int YUVTables[4][256];
extern const unsigned int **clamp_ytable;

unsigned int func_01EAD250(unsigned int count, unsigned int column)
{
    do {
        const unsigned char *chroma_u = S.chroma_u;
        const unsigned char *chroma_v = S.chroma_v;
        unsigned int u = *chroma_u;
        unsigned int v = *chroma_v;
        const unsigned char *luma0 = S.luma[0];
        unsigned int y0 = *luma0;
        int green = YUVTables[2][u] + YUVTables[1][v];
        int red = YUVTables[3][v];
        int blue = YUVTables[0][u];
        const unsigned int *clamp = clamp_ytable[y0];
        unsigned int *destination0;
        unsigned int *destination1;
        const unsigned char *luma1;

        ++column;
        S.luma[0] = luma0 + 1;
        destination0 = S.destination[0];
        destination1 = S.destination[1];
        *destination0 = (clamp[red] << 16) | (clamp[green] << 8) | clamp[blue];

        luma1 = S.luma[1];
        clamp = clamp_ytable[*luma1];
        S.destination[0] = destination0 + 1;
        S.destination[1] = destination1 + 1;
        S.luma[1] = luma1 + 1;
        *destination1 = (clamp[red] << 16) | (clamp[green] << 8) | clamp[blue];

        if ((column & 1) == 0) {
            S.chroma_u = chroma_u + 1;
            S.chroma_v = chroma_v + 1;
        }
    } while (--count != 0);

    return column;
}
