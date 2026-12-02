/*
 * Two-row scalar 32-bit YUV blit callback at 0x01EAD520.
 * The 32-bit alpha descriptor supplies a positive count and a starting x.
 * The return carries the updated x to the next blit, whose chroma phase
 * depends on its parity.
 *
 * USA boot, pinned GNU EE (-quiet -O2 -G0) and pinned GNU assembler.
 * The isolated link emits 456 of 468 expected body bytes and first differs
 * at +0x00, with a 64-byte frame in place of the retail 80-byte frame.
 * Revisit the loop's live ranges when a measured route or source analogue
 * reproduces the nine saved registers and the serial channel packing.
 */
struct YuvBlitState {
    unsigned int *out0;
    unsigned int *out1;
    const unsigned char *y0;
    const unsigned char *y1;
    const unsigned char *u;
    const unsigned char *v;
    const unsigned char *alpha0;
    const unsigned char *alpha1;
};

extern struct YuvBlitState S;
extern int YUVTables[4][256];
extern unsigned int **clamp_ytable;

unsigned int func_01EAD520(unsigned int count, unsigned int x)
{
    do {
        unsigned int v;
        unsigned int u;
        unsigned int y;
        unsigned int alpha;
        int red;
        int green;
        int blue;
        const unsigned int *clamp;
        const unsigned char *y0;
        const unsigned char *y1;
        const unsigned char *alpha0;
        const unsigned char *alpha1;
        const unsigned char *u_cursor;
        const unsigned char *v_cursor;
        unsigned int *out0;
        unsigned int *out1;
        unsigned int pixel;

        ++x;
        v_cursor = S.v;
        y0 = S.y0;
        u_cursor = S.u;
        v = *v_cursor;
        y = *y0;
        u = *u_cursor;
        clamp = clamp_ytable[y];
        red = YUVTables[3][v];
        green = YUVTables[2][u] + YUVTables[1][v];
        S.y0 = y0 + 1;
        alpha0 = S.alpha0;
        blue = YUVTables[0][u];
        alpha = *alpha0;
        pixel = (alpha << 24) | (clamp[red] << 16) |
                (clamp[green] << 8) | clamp[blue];
        out0 = S.out0;
        out1 = S.out1;
        *out0 = pixel;
        S.alpha0 = alpha0 + 1;

        y1 = S.y1;
        clamp = clamp_ytable[*y1];
        alpha1 = S.alpha1;
        S.y1 = y1 + 1;
        pixel = ((unsigned int)*alpha1 << 24) | (clamp[red] << 16) |
                (clamp[green] << 8) | clamp[blue];
        *out1 = pixel;
        S.alpha1 = alpha1 + 1;
        S.out0 = out0 + 1;
        S.out1 = out1 + 1;

        if ((x & 1) == 0) {
            S.u = u_cursor + 1;
            S.v = v_cursor + 1;
        }
    } while (--count != 0);
    return x;
}
