/* RAC5 role
 * Symbol: func_01EAD520
 * Name: ConvertTwoLines32Alpha
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts pairs of pixels from two neighboring lines of planar
 *   video with an alpha plane to 32-bit pixels, with the alpha byte in the top
 *   eight bits. Returns the column that follows.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   32-bit format with alpha. S holds the positions of both lines, including two
 *   alpha pointers. The factors that YUV_init gives to the tables, 2.018 and
 *   0.391 for the byte at S + 0x10 and 1.596 and 0.814 for the one at S + 0x14,
 *   are those of Cb and Cr. Flag 0x10000 exchanges the planes together with the
 *   tables; BinkOpen sets it for the older formats BIKf and BIKg, and the films
 *   of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EAD520, one placement
 */

/* USA boot 0x01EAD520, 468 bytes. */
typedef struct {
    unsigned int *out[2];
    const unsigned char *luma[2];
    const unsigned char *cb;
    const unsigned char *cr;
    const unsigned char *alpha[2];
} LineState;

extern LineState S;                         /* positions in the output and in the planes */
extern int YUVTables[4][256];
extern int **clamp_ytable;

unsigned int func_01EAD520(int count, unsigned int x)
{
    int left = count;

    do {
        const unsigned char *cb = S.cb;
        const unsigned char *cr = S.cr;
        int blue = YUVTables[0][*cb];
        int green = YUVTables[2][*cb] + YUVTables[1][*cr];
        int red = YUVTables[3][*cr];
        unsigned int *first = S.out[0];
        unsigned int *second = S.out[1];
        int *luma = clamp_ytable[*S.luma[0]++];

        x++;
        *first = (*S.alpha[0]++ << 24) | (luma[red] << 16) | (luma[green] << 8) | luma[blue];
        luma = clamp_ytable[*S.luma[1]++];
        *second = (*S.alpha[1]++ << 24) | (luma[red] << 16) | (luma[green] << 8) | luma[blue];
        S.out[0] = first + 1;
        S.out[1] = second + 1;
        if ((x & 1) == 0) {
            S.cb = cb + 1;
            S.cr = cr + 1;
        }
    } while (--left);
    return x;
}
