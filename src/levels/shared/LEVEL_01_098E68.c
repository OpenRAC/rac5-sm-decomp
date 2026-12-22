/* RAC5 role
 * Symbol: func_098E68
 * Name: SetupViewport
 * Kind: descriptive
 * Subsystem: Graphics / Viewport
 * Confidence: high
 * Behavior: Fills a viewport record from integer bounds, an origin, a depth
 *   value, two scales and a flag. It stores the offsets from the origin, the
 *   biased depth, the half width and half height and their scaled values. It
 *   then writes the output matrix as the source matrix with its columns scaled
 *   by the half width, the negated half height and a fixed depth factor.
 * Evidence: All inputs come from the parameters and the source matrix at
 *   0x80 of the record, and the products are written to the matrix at 0x00.
 *   The fixed factor is 8388607.5, half of the 24-bit depth range. The use of
 *   the flag at 0xE0 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x098E68, LEVEL_02.REL + 0x09F538,
 *   LEVEL_03.REL + 0x098BF0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x098E68 */
typedef struct {
    float out[16];
    float pad_40[16];
    float src[16];
    float dx;
    float dy;
    float depth;
    float half_w;
    float half_h;
    float scale_x;
    float scale_y;
    int pad_DC;
    int flag;
} Viewport;

void func_098E68(Viewport *v, int x, int y, int w, int h, int ox, int oy, int flag, float depth, float sx, float sy)
{
    float hw;
    float hh;
    float nhh;

    hw = (float)(w >> 1);
    hh = (float)(h >> 1);
    v->dx = (float)(x - ox);
    v->dy = (float)(y - oy);
    v->depth = depth + 8388607.5f;
    v->half_w = hw;
    v->half_h = hh;
    v->scale_x = hw * sx;
    v->scale_y = hh * sy;
    nhh = -hh;
    v->out[0] = hw * v->src[0];
    v->out[4] = hw * v->src[4];
    v->out[8] = hw * v->src[8];
    v->out[12] = hw * v->src[12];
    v->out[1] = nhh * v->src[1];
    v->out[5] = nhh * v->src[5];
    v->out[9] = nhh * v->src[9];
    v->out[13] = nhh * v->src[13];
    v->out[2] = v->src[2] * -8388607.5f;
    v->out[6] = v->src[6] * -8388607.5f;
    v->out[10] = v->src[10] * -8388607.5f;
    v->out[14] = v->src[14] * -8388607.5f;
    v->out[3] = v->src[3];
    v->out[7] = v->src[7];
    v->out[11] = v->src[11];
    v->out[15] = v->src[15];
    v->flag = flag;
}
