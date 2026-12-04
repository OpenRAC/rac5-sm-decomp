/* USA boot alpha blit row callback at 0x01EAD3D8, 328 retail bytes.
 * The 32-bit format descriptor at 0x01EFC100 supplies this callback.
 * The pinned GNU EE compiler and assembler link 332 bytes, with 71
 * differing words beginning at +0x04. Revisit the luma and clamp-row
 * lifetimes in the loop to recover the five saved registers and retail
 * channel lookup order.
 */

typedef struct {
    unsigned char *destination;
    unsigned char *destination_next_row;
    const unsigned char *luma;
    const unsigned char *luma_next_row;
    const unsigned char *chroma_u;
    const unsigned char *chroma_v;
    const unsigned char *alpha;
    const unsigned char *alpha_next_row;
} YuvBlitState;

extern YuvBlitState S;
extern int YUVTables[4][256];
extern unsigned int **clamp_ytable;

void func_01EAD3D8(unsigned int x, int width)
{
    while (width-- != 0) {
        const unsigned char *v = S.chroma_v;
        const unsigned char *y = S.luma;
        const unsigned char *u = S.chroma_u;
        unsigned int v_sample = *v;
        unsigned int y_sample = *y;
        unsigned int u_sample = *u;
        const unsigned int *clamp = clamp_ytable[y_sample];
        int green_index = YUVTables[2][u_sample] + YUVTables[1][v_sample];
        int red_index = YUVTables[3][v_sample];
        const unsigned char *alpha;
        unsigned int *destination;
        unsigned int red;
        unsigned int green;
        unsigned int blue;
        unsigned int pixel;

        S.luma = y + 1;

        alpha = S.alpha;
        blue = clamp[YUVTables[0][u_sample]];
        red = clamp[red_index] << 16;
        green = clamp[green_index] << 8;
        pixel = ((unsigned int)*alpha << 24) | red | green | blue;

        destination = (unsigned int *)S.destination;
        *destination = pixel;
        S.alpha = alpha + 1;
        S.destination = (unsigned char *)(destination + 1);

        if ((++x & 1) == 0) {
            S.chroma_u = u + 1;
            S.chroma_v = v + 1;
        }
    }
}
