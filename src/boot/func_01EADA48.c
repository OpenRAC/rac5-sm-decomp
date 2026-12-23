/* RAC5 role
 * Symbol: func_01EADA48
 * Name: ConvertLine16Alpha
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts one line of planar video with an alpha plane to 16-bit
 *   pixels. Works like the opaque version and puts the top bit of the alpha
 *   byte into bit 15.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   16-bit format with one alpha bit. The pointer at offset 0x18 of S is only
 *   used by the alpha versions.
 * Scope: SCUS_976.15, BOOT 0x01EADA48, one placement
 */

/* USA boot 0x01EADA48, 388 bytes. */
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

void func_01EADA48(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *cr = S.cr;
        const unsigned char *cb = S.cb;
        int red = YUVTables[0][*cr];
        int green = YUVTables[2][*cr] + YUVTables[1][*cb];
        int blue = YUVTables[3][*cb];
        unsigned short *out = S.out[0];
        int luma = ytable[*S.luma[0]++];

        *out = clamp_r[256 + red + luma] | clamp_g[256 + green + luma] | clamp_b[256 + blue + luma]
            | ((*S.alpha[0]++ & 0x80) << 8);
        S.out[0] = out + 1;
        x++;
        if ((x & 1) == 0) {
            S.cr = cr + 1;
            S.cb = cb + 1;
        }
    }
}
