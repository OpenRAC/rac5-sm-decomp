/* RAC5 role
 * Symbol: func_01E78A38
 * Name: DRAW_SetupViewport
 * Kind: descriptive
 * Subsystem: Graphics / Viewport
 * Confidence: high
 * Behavior: Fills the viewport part of a view from integer bounds, an
 *   origin, a depth value, two scales and a context number. It stores the
 *   offsets from the origin, the biased depth, the half width and half height
 *   and their scaled values. It then writes the screen matrix as the
 *   projection matrix with its columns scaled by the half width, the negated
 *   half height and a fixed depth factor.
 * Evidence: DRAW_ApplyDisplay__FPC7MATRIX4N20Ui calls this function for both
 *   views of a context with the values of VRAM_GetViewport__FPiN30 and
 *   VRAM_GetOffset__FPiT0. The fixed factor 8388607.5 is half of the 24-bit
 *   depth range.
 * Scope: SCUS_976.15, BOOT 0x01E78A38, one placement
 */

/* USA boot 0x01E78A38, 356 bytes. */
typedef struct {
    float screen[16];
    float opaque_40[16];
    float projection[16];
    float offset_x;
    float offset_y;
    float depth;
    float half_width;
    float half_height;
    float scale_x;
    float scale_y;
    float base_depth;
    unsigned int context;
} DrawView;

void func_01E78A38(DrawView *view, float depth, float scale_x, float scale_y, int x, int y, int width, int height,
                   int origin_x, int origin_y, unsigned int context)
{
    float half_width;
    float half_height;
    float flipped;

    half_width = (float)(width >> 1);
    half_height = (float)(height >> 1);
    view->offset_x = (float)(x - origin_x);
    view->offset_y = (float)(y - origin_y);
    view->depth = depth + 8388607.5f;
    view->half_width = half_width;
    view->half_height = half_height;
    view->scale_x = half_width * scale_x;
    view->scale_y = half_height * scale_y;
    flipped = -half_height;
    view->screen[0] = half_width * view->projection[0];
    view->screen[4] = half_width * view->projection[4];
    view->screen[8] = half_width * view->projection[8];
    view->screen[12] = half_width * view->projection[12];
    view->screen[1] = flipped * view->projection[1];
    view->screen[5] = flipped * view->projection[5];
    view->screen[9] = flipped * view->projection[9];
    view->screen[13] = flipped * view->projection[13];
    view->screen[2] = view->projection[2] * -8388607.5f;
    view->screen[6] = view->projection[6] * -8388607.5f;
    view->screen[10] = view->projection[10] * -8388607.5f;
    view->screen[14] = view->projection[14] * -8388607.5f;
    view->screen[3] = view->projection[3];
    view->screen[7] = view->projection[7];
    view->screen[11] = view->projection[11];
    view->screen[15] = view->projection[15];
    view->context = context;
}
