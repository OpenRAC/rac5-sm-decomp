/* RAC5 role
 * Symbol: func_08CC08
 * Name: DrawQueuedQuad
 * Kind: descriptive
 * Subsystem: Rendering / Textured quads
 * Confidence: medium
 * Behavior: Queue callback that draws one recorded quad. It sets the pool
 *   mask D_001A58C4 to the single bit of the pool of the view, then passes the
 *   position, material, size, color, axis and depth bias of the record to the
 *   quad drawing function.
 * Evidence: func_08C0F8 projects the point and emits a textured quad with a
 *   color. The function that fills the 40-byte record registers this function
 *   as its callback once per enabled pool. The meaning of the depth bias is
 *   taken from its use in the vertex depth.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x08CC08; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x08CC08 */
typedef struct {
    char pad00[0xE0];
    unsigned int pool;
} View;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 position;
    int material;
    float axis_x;
    float axis_y;
    float width;
    float height;
    unsigned int color;
    int depth_bias;
} QuadRecord;

typedef struct {
    unsigned int mask;
} PoolMask;

extern PoolMask D_001A58C4;

extern void func_08C0F8(const View *view, const Vec3 *point, int material, float width, float height,
                        unsigned int color, float axis_x, float axis_y, int depth_bias);

void func_08CC08(const View *view, const QuadRecord *quad)
{
    D_001A58C4.mask = 1u << view->pool;
    func_08C0F8(view, &quad->position, quad->material, quad->width, quad->height, quad->color, quad->axis_x,
                quad->axis_y, quad->depth_bias);
}
