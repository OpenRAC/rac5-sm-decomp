/* RAC5 role
 * Symbol: func_074038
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
 * Evidence: func_073FD8 inserts the entry in a list sorted by the packed key
 *   word and starting at D_001ACDE8. D_001ACDD4 is the entry count, D_001ACDD8
 *   and D_001ACDE0 hold the range per layer. The argument names follow the
 *   caller, which walks the parts of a mesh; the meaning of the option and
 *   buffer bits is not proven.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x074038, LEVEL_21.REL + 0x074038; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x074038 */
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

extern DrawEntry D_001A2DD0[1024];
extern Counter D_001ACDD4;
extern u16 D_001ACDD8[4];
extern u16 D_001ACDE0[4];
extern DrawEntry *D_001ACDE8[4][768];

extern void func_073FD8(DrawEntry **head, DrawEntry *entry);

void func_074038(u16 matrix, u16 texture, u16 group, u32 colour, u32 option, u32 layer, u32 flag, u32 buffer,
                 u32 second, u32 first, u8 alpha, u8 pass, void *material, u32 tint, u32 context, u16 depth,
                 float scale)
{
    if (D_001ACDD4.value < 1024 && texture < 768) {
        D_001ACDD8[layer] = D_001ACDD8[layer] < texture ? D_001ACDD8[layer] : texture;
        D_001ACDE0[layer] = texture < D_001ACDE0[layer] ? D_001ACDE0[layer] : texture;
        D_001A2DD0[D_001ACDD4.value].index = D_001ACDD4.value;
        D_001A2DD0[D_001ACDD4.value].layer = layer;
        D_001A2DD0[D_001ACDD4.value].texture = texture;
        D_001A2DD0[D_001ACDD4.value].group = group;
        D_001A2DD0[D_001ACDD4.value].depth = depth;
        D_001A2DD0[D_001ACDD4.value].matrix = matrix;
        D_001A2DD0[D_001ACDD4.value].option = option;
        D_001A2DD0[D_001ACDD4.value].flag = flag;
        D_001A2DD0[D_001ACDD4.value].scale = scale;
        D_001A2DD0[D_001ACDD4.value].alpha = alpha;
        D_001A2DD0[D_001ACDD4.value].pass = pass;
        D_001A2DD0[D_001ACDD4.value].colour = colour;
        D_001A2DD0[D_001ACDD4.value].buffer = buffer;
        D_001A2DD0[D_001ACDD4.value].material = material;
        D_001A2DD0[D_001ACDD4.value].tint = tint;
        D_001A2DD0[D_001ACDD4.value].second = second;
        D_001A2DD0[D_001ACDD4.value].first = first;
        D_001A2DD0[D_001ACDD4.value].context = context;
        D_001A2DD0[D_001ACDD4.value].next = 0;
        func_073FD8(&D_001ACDE8[layer][texture], &D_001A2DD0[D_001ACDD4.value]);
        D_001ACDD4.value++;
    }
}
