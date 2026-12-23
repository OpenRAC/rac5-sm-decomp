/* RAC5 role
 * Symbol: func_09D098
 * Name: DrawQueuedQuad
 * Kind: descriptive
 * Subsystem: Rendering / Textured quads
 * Confidence: medium
 * Behavior: Queue callback that draws one recorded quad. It sets the pool
 *   mask D_001FF474 to the single bit of the pool of the view, then passes the
 *   position, material, size, color, axis and depth bias of the record to the
 *   quad drawing function.
 * Evidence: func_09C588 projects the point and emits a textured quad with a
 *   color. The function that fills the 40-byte record registers this function
 *   as its callback once per enabled pool. The meaning of the depth bias is
 *   taken from its use in the vertex depth.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x09D098; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x09D098 */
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

extern PoolMask D_001FF474;

extern void func_09C588(const View *view, const Vec3 *point, int material, float width, float height,
                        unsigned int color, float axis_x, float axis_y, int depth_bias);

void func_09D098(const View *view, const QuadRecord *quad)
{
    D_001FF474.mask = 1u << view->pool;
    func_09C588(view, &quad->position, quad->material, quad->width, quad->height, quad->color, quad->axis_x,
                quad->axis_y, quad->depth_bias);
}
