/* RAC5 role
 * Symbol: DRAW_Render__F10DRAW_LayerT0Ui
 * Name: DRAW_Render
 * Kind: recovered
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Draws a range of layers of one draw context when drawing is
 *   enabled. Submits the meshes that lie in the range between a begin and an
 *   end call, then runs the callbacks registered for each layer in order.
 * Evidence: The boot symbol table names this address. The per-layer mesh
 *   counts are running totals, so their difference gives the meshes of the
 *   range. func_01E79380, func_01E79510 and func_01E794A8 start, draw and end
 *   the batch. Layers 20 to 23 use the second mode.
 * Scope: SCUS_976.15, BOOT 0x01E7A0C0, one placement
 */

/* USA boot 0x01E7A0C0, 316 bytes. The callback argument is an opaque 32-bit
 * value. Only the fields read here are named.
 */
typedef unsigned char DrawRenderByte;
typedef struct DrawRenderMesh {
    DrawRenderByte opaque[20];
} DrawRenderMesh;
typedef struct DrawRenderNode {
    struct DrawRenderNode *next;
    void (*callback)(int layer, unsigned int argument);
    unsigned int argument;
} DrawRenderNode;
typedef struct DrawRenderContext {
    DrawRenderByte opaque_0[0x28];
    DrawRenderMesh *meshAnchor;
    DrawRenderByte opaque_2c[8];
    unsigned short prefix[33];
    DrawRenderByte opaque_76[0xDC8 - 0x76];
    DrawRenderNode *callbacks[64];
    DrawRenderByte opaque_ec8[0x844];
} DrawRenderContext;
typedef char DrawRenderMesh_size[sizeof(DrawRenderMesh)==20 ? 1 : -1];
typedef char DrawRenderNode_size[sizeof(DrawRenderNode)==12 ? 1 : -1];
typedef char DrawRenderContext_size[sizeof(DrawRenderContext)==0x170C ? 1 : -1];
extern unsigned char g_bDoDraw;
extern DrawRenderContext D_01F67E50[];
extern void func_01E79380(int mode, unsigned int context);
extern void func_01E79510(DrawRenderMesh *begin, DrawRenderMesh *end);
extern void func_01E794A8(int mode);

void DRAW_Render__F10DRAW_LayerT0Ui(int first, int last, unsigned int context)
{
    if (g_bDoDraw != 0) {
        int stop = last + 1;
        unsigned int beginCount = D_01F67E50[context].prefix[first];
        unsigned int endCount = D_01F67E50[context].prefix[stop];
        int mode = ((unsigned int)first - 20u) < 4u;
        DrawRenderNode **heads;
        DrawRenderNode **cursor;
        int layer;
        DrawRenderNode **end;
        if ((int)endCount - (int)beginCount > 0) {
            DrawRenderMesh *base = D_01F67E50[context].meshAnchor;
            DrawRenderMesh *begin = base + beginCount;
            DrawRenderMesh *limit = base + endCount;
            func_01E79380(mode, context);
            func_01E79510(begin, limit);
            func_01E794A8(mode);
        }
        heads = D_01F67E50[context].callbacks;
        cursor = heads + first;
        end = heads + stop;
        layer = first;
        while (cursor != end) {
            DrawRenderNode *node = *cursor;
            while (node != 0) {
                node->callback(layer, node->argument);
                node = node->next;
            }
            cursor++;
            layer++;
        }
    }
}
