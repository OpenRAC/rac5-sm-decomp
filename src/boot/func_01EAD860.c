/* RAC5 role
 * Symbol: func_01EAD860
 * Name: ConvertTwoLines16
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts pairs of pixels from two neighboring lines of planar
 *   video to 16-bit pixels. Both lines share the chroma values, which advance
 *   after every second column. Returns the column that follows.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   opaque 16-bit format. YUV_init builds the brightness and clamp tables, and
 *   S holds the positions of both lines.
 * Scope: SCUS_976.15, BOOT 0x01EAD860, one placement
 */

/* USA boot 0x01EAD860, 488 bytes. */
typedef struct {
    unsigned short *out[2];
    const unsigned char *luma[2];
    const unsigned char *cr;
    const unsigned char *cb;
    const unsigned char *alpha[2];
} LineState;

extern LineState S;                         /* positions in the output and in the planes */
extern int YUVTables[4][256];
extern int *ytable;
extern int *clamp_r;
extern int *clamp_g;
extern int *clamp_b;

unsigned int func_01EAD860(int count, unsigned int x)
{
    int left = count;

    do {
        unsigned short *first = S.out[0];
        unsigned short *second = S.out[1];
        const unsigned char *cr = S.cr;
        const unsigned char *cb = S.cb;
        int red = YUVTables[0][*cr];
        int green = YUVTables[2][*cr] + YUVTables[1][*cb];
        int blue = YUVTables[3][*cb];
        int luma = ytable[*S.luma[0]++];

        x++;
        *first = clamp_r[256 + red + luma] | clamp_g[256 + green + luma] | clamp_b[256 + blue + luma];
        luma = ytable[*S.luma[1]++];
        *second = clamp_r[256 + red + luma] | clamp_g[256 + green + luma] | clamp_b[256 + blue + luma];
        S.out[0] = first + 1;
        S.out[1] = second + 1;
        if ((x & 1) == 0) {
            S.cr = cr + 1;
            S.cb = cb + 1;
        }
    } while (--left);
    return x;
}
