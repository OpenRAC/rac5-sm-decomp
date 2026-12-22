/* RAC5 role
 * Symbol: func_01E895A8
 * Name: BuildPerspectiveMatrix
 * Kind: descriptive
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Fills a 4 by 4 perspective matrix from a horizontal scale, a
 *   vertical scale and the two depth planes.
 * Evidence: rac5_setup_projection_1E89630 passes the reciprocals of two
 *   half-angle tangents as the scales. The third row holds the depth term and
 *   -1, the fourth the depth offset.
 * Scope: SCUS_976.15, BOOT 0x01E895A8, one placement
 */

/* USA boot 0x01E895A8, 132 bytes. The rows are written one after the other
 * through a small helper.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

static inline void SetRow(Vec4 *row, float x, float y, float z, float w)
{
    row->x = x;
    row->y = y;
    row->z = z;
    row->w = w;
}

void func_01E895A8(Vec4 *out, float x, float y, float a, float b)
{
    float inv = 1.0f / (a - b);
    float depth = (b + a) * inv;
    float offset = (b + b) * a * inv;

    SetRow(&out[0], x, 0.0f, 0.0f, 0.0f);
    SetRow(&out[1], 0.0f, y, 0.0f, 0.0f);
    SetRow(&out[2], 0.0f, 0.0f, depth, -1.0f);
    SetRow(&out[3], 0.0f, 0.0f, offset, 0.0f);
}
