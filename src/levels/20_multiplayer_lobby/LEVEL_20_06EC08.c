/* RAC5 role
 * Symbol: func_06EC08
 * Name: QueueMeshPart
 * Kind: descriptive
 * Subsystem: Render / Draw queue
 * Confidence: high
 * Behavior: Adds one mesh part to the draw queue when fewer than 1024
 *   entries are queued and the texture index is below 768. It updates the
 *   lowest and the highest texture index of the layer, fills the next queue
 *   entry with the packed matrix, texture, depth, layer and option bits, the
 *   scale, the colours and the draw data, links the entry into the list of its
 *   layer and texture, and advances the entry count.
 * Evidence: func_06EBA8 inserts the entry in a list sorted by the packed key
 *   word and starting at D_0016EA68. D_0016EA54 is the entry count, D_0016EA58
 *   and D_0016EA60 hold the range per layer. The argument names follow the
 *   caller, which walks the parts of a mesh; the meaning of the option and
 *   buffer bits is not proven.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x06EC08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x06EC08 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DrawEntry {
    u8 alpha;
    u8 pass;
    u8 index;
    u32 option : 1;
    u32 flag : 1;
    u32 group : 3;
    u32 buffer : 2;
    u32 spare : 1;
    u32 matrix : 9;
    u32 depth : 11;
    u32 texture : 10;
    u32 layer : 2;
    float scale;
    u32 colour;
    u32 tint;
    u32 second;
    u32 first;
    u32 context;
    void *material;
    struct DrawEntry *next;
} DrawEntry;

typedef struct Counter {
    u16 value;
} Counter;

extern DrawEntry D_00164A50[1024];
extern Counter D_0016EA54;
extern u16 D_0016EA58[4];
extern u16 D_0016EA60[4];
extern DrawEntry *D_0016EA68[4][768];

extern void func_06EBA8(DrawEntry **head, DrawEntry *entry);

void func_06EC08(u16 matrix, u16 texture, u16 group, u32 colour, u32 option, u32 layer, u32 flag, u32 buffer,
                 u32 second, u32 first, u8 alpha, u8 pass, void *material, u32 tint, u32 context, u16 depth,
                 float scale)
{
    if (D_0016EA54.value < 1024 && texture < 768) {
        D_0016EA58[layer] = D_0016EA58[layer] < texture ? D_0016EA58[layer] : texture;
        D_0016EA60[layer] = texture < D_0016EA60[layer] ? D_0016EA60[layer] : texture;
        D_00164A50[D_0016EA54.value].index = D_0016EA54.value;
        D_00164A50[D_0016EA54.value].layer = layer;
        D_00164A50[D_0016EA54.value].texture = texture;
        D_00164A50[D_0016EA54.value].group = group;
        D_00164A50[D_0016EA54.value].depth = depth;
        D_00164A50[D_0016EA54.value].matrix = matrix;
        D_00164A50[D_0016EA54.value].option = option;
        D_00164A50[D_0016EA54.value].flag = flag;
        D_00164A50[D_0016EA54.value].scale = scale;
        D_00164A50[D_0016EA54.value].alpha = alpha;
        D_00164A50[D_0016EA54.value].pass = pass;
        D_00164A50[D_0016EA54.value].colour = colour;
        D_00164A50[D_0016EA54.value].buffer = buffer;
        D_00164A50[D_0016EA54.value].material = material;
        D_00164A50[D_0016EA54.value].tint = tint;
        D_00164A50[D_0016EA54.value].second = second;
        D_00164A50[D_0016EA54.value].first = first;
        D_00164A50[D_0016EA54.value].context = context;
        D_00164A50[D_0016EA54.value].next = 0;
        func_06EBA8(&D_0016EA68[layer][texture], &D_00164A50[D_0016EA54.value]);
        D_0016EA54.value++;
    }
}
