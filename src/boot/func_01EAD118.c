/* RAC5 role
 * Symbol: func_01EAD118
 * Name: ConvertLine32
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts one line of planar video to 32-bit pixels. For each
 *   pixel it adds the color parts from the chroma tables to the brightness
 *   entry, limits them through the clamp table and writes the packed result.
 *   The chroma positions advance after every second column.
 * Evidence: The pixel format table at 0x01EFC0E0 holds its address for the
 *   opaque 32-bit format. YUV_init builds YUVTables and clamp_ytable, and S
 *   holds the plane positions. The factors that YUV_init gives to the tables,
 *   2.018 and 0.391 for the byte at S + 0x10 and 1.596 and 0.814 for the one at
 *   S + 0x14, are those of Cb and Cr. Flag 0x10000 exchanges the planes together
 *   with the tables; BinkOpen sets it for the older formats BIKf and BIKg, and
 *   the films of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EAD118, one placement
 */

/* USA boot 0x01EAD118, 308 bytes. */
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

void func_01EAD118(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *cb = S.cb;
        const unsigned char *cr = S.cr;
        int blue = YUVTables[0][*cb];
        int green = YUVTables[2][*cb] + YUVTables[1][*cr];
        int red = YUVTables[3][*cr];
        int *luma = clamp_ytable[*S.luma[0]++];
        unsigned int *out = S.out[0];

        x++;
        S.out[0] = out + 1;
        *out = (luma[red] << 16) | (luma[green] << 8) | luma[blue];
        if ((x & 1) == 0) {
            S.cb = cb + 1;
            S.cr = cr + 1;
        }
    }
}
