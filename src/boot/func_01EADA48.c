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
 *   used by the alpha versions. The factors that YUV_init gives to the tables,
 *   2.018 and 0.391 for the byte at S + 0x10 and 1.596 and 0.814 for the one at
 *   S + 0x14, are those of Cb and Cr. Flag 0x10000 exchanges the planes together
 *   with the tables; BinkOpen sets it for the older formats BIKf and BIKg, and
 *   the films of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EADA48, one placement
 */

/* USA boot 0x01EADA48, 388 bytes. */
typedef struct {
    unsigned short *out[2];
    const unsigned char *luma[2];
    const unsigned char *cb;
    const unsigned char *cr;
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
        const unsigned char *cb = S.cb;
        const unsigned char *cr = S.cr;
        int blue = YUVTables[0][*cb];
        int green = YUVTables[2][*cb] + YUVTables[1][*cr];
        int red = YUVTables[3][*cr];
        unsigned short *out = S.out[0];
        int luma = ytable[*S.luma[0]++];

        *out = clamp_r[256 + blue + luma] | clamp_g[256 + green + luma] | clamp_b[256 + red + luma]
            | ((*S.alpha[0]++ & 0x80) << 8);
        S.out[0] = out + 1;
        x++;
        if ((x & 1) == 0) {
            S.cb = cb + 1;
            S.cr = cr + 1;
        }
    }
}
