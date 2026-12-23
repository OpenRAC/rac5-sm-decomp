/* RAC5 role
 * Symbol: func_01EAD3D8
 * Name: ConvertLine32Alpha
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts one line of planar video with an alpha plane to 32-bit
 *   pixels. Works like the opaque version and puts the alpha byte into the top
 *   eight bits.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   32-bit format with alpha. The pointer at offset 0x18 of S is only used by
 *   the alpha versions.
 * Scope: SCUS_976.15, BOOT 0x01EAD3D8, one placement
 */

/* USA boot 0x01EAD3D8, 328 bytes. */
typedef struct {
    unsigned int *out[2];
    const unsigned char *luma[2];
    const unsigned char *cr;
    const unsigned char *cb;
    const unsigned char *alpha[2];
} LineState;

extern LineState S;                         /* positions in the output and in the planes */
extern int YUVTables[4][256];
extern int **clamp_ytable;

void func_01EAD3D8(unsigned int x, int count)
{
    while (count--) {
        unsigned int *out = S.out[0];
        const unsigned char *cr = S.cr;
        const unsigned char *cb = S.cb;
        int red = YUVTables[0][*cr];
        int green = YUVTables[2][*cr] + YUVTables[1][*cb];
        int blue = YUVTables[3][*cb];
        int *luma = clamp_ytable[*S.luma[0]++];

        *out = (*S.alpha[0]++ << 24) | (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        S.out[0] = out + 1;
        x++;
        if ((x & 1) == 0) {
            S.cr = cr + 1;
            S.cb = cb + 1;
        }
    }
}
