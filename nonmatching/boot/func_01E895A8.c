/* USA SCUS_976.15 boot, 0x01E895A8. Builds a projection matrix.
 * The four vector writes keep the depth term and -1 in separate fields.
 * Isolated SN link with gnu-ee-trial-divpad -O2 -G0 and the GNU assembler
 * reproduces all 132 body bytes. The next four alignment bytes are excluded.
 * Provisional types and symbol. No matching credit claimed.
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
