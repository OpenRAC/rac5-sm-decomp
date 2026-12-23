/* RAC5 role
 * Symbol: func_01EAD6F8
 * Name: ConvertLine16
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts one line of planar video to 16-bit pixels. For each
 *   pixel it adds the color parts from the chroma tables to the brightness
 *   value and combines three table entries that are already limited and
 *   shifted. The chroma positions advance after every second column.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   opaque 16-bit format. YUV_init builds clamp_r, clamp_g and clamp_b with
 *   the shifts of the packed format.
 * Scope: SCUS_976.15, BOOT 0x01EAD6F8, one placement
 */

/* USA boot 0x01EAD6F8, 356 bytes. */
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

void func_01EAD6F8(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *cr = S.cr;
        const unsigned char *cb = S.cb;
        int red = YUVTables[0][*cr];
        int green = YUVTables[2][*cr] + YUVTables[1][*cb];
        int blue = YUVTables[3][*cb];
        int luma = ytable[*S.luma[0]++];
        unsigned short *out = S.out[0];

        x++;
        *out = clamp_r[256 + red + luma] | clamp_g[256 + green + luma] | clamp_b[256 + blue + luma];
        S.out[0] = out + 1;
        if ((x & 1) == 0) {
            S.cr = cr + 1;
            S.cb = cb + 1;
        }
    }
}
