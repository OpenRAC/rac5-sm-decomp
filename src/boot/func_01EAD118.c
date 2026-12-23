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
 *   holds the plane positions.
 * Scope: SCUS_976.15, BOOT 0x01EAD118, one placement
 */

/* USA boot 0x01EAD118, 308 bytes. */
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

void func_01EAD118(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *cr = S.cr;
        const unsigned char *cb = S.cb;
        int red = YUVTables[0][*cr];
        int green = YUVTables[2][*cr] + YUVTables[1][*cb];
        int blue = YUVTables[3][*cb];
        int *luma = clamp_ytable[*S.luma[0]++];
        unsigned int *out = S.out[0];

        x++;
        S.out[0] = out + 1;
        *out = (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        if ((x & 1) == 0) {
            S.cr = cr + 1;
            S.cb = cb + 1;
        }
    }
}
