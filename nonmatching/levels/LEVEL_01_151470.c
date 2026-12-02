/* LEVEL_01:0x151470 -- compact off-grid effects into linked cell entries. */
typedef struct {
    unsigned short type, flags;
    char pad04[0x24];
    float position[3];
    char pad34[4];
    unsigned int marker;
    char pad3c[0x14];
    int column, row;
    char pad58[0x2c];
} Effect;

struct Batch {
    struct Batch *next;
    char pad04[8];
    Effect *items;
    int count;
};

typedef struct {
    int min_x, min_z, max_x, max_z;
} Bounds;

typedef struct {
    unsigned char x, z;
    unsigned short y;
    unsigned short flags_link;
} CellEntry;

typedef struct {
    char pad00[0x22c];
    struct Batch *batches;
    char pad230[0x264];
    unsigned char refreshed;
    char pad495[7];
    CellEntry pool[1024];
    unsigned int free_head;
    int width, height;
    char pad1ca8[4];
    float origin[3];
    char pad1cb8[0xc];
    float quantize[3];
    float expand[3];
    Bounds bounds;
} Grid;

extern Grid D_00391B98;
extern int func_151368(int column, int row);

static __inline__ int Quantize(float input, int maximum)
{
    int value = (int)input;
    value = value < maximum ? value : maximum;
    return value < 0 ? 0 : value;
}

void func_151470(void)
{
    Bounds bounds = D_00391B98.bounds;
    struct Batch *batch;

    for (batch = D_00391B98.batches; batch != 0; batch = batch->next) {
        Effect *entry = batch->items;
        Effect *end = entry + batch->count;

        while (entry != end) {
            if (entry->type == 2 &&
                ((entry->column < bounds.min_x) | (bounds.max_x < entry->column) |
                 (entry->row < bounds.min_z) | (bounds.max_z < entry->row))) {
                unsigned int free = D_00391B98.free_head;

                if (free != 0xfff) {
                    CellEntry *packed = &D_00391B98.pool[free];
                    unsigned short *head;
                    int x, y, z;

                    D_00391B98.free_head = packed->flags_link >> 4;
                    head = (unsigned short *)(unsigned int)func_151368(entry->column, entry->row);
                    packed->flags_link = (packed->flags_link & 15) | (*head << 4);
                    *head = free;
                    x = Quantize((entry->position[0] - (D_00391B98.origin[0] + (float)entry->column * 16.0f))
                                * D_00391B98.quantize[0], 255);
                    y = Quantize((entry->position[1] - D_00391B98.origin[1]) * D_00391B98.quantize[1], 65535);
                    z = Quantize((entry->position[2] - (D_00391B98.origin[2] + (float)entry->row * 16.0f))
                                * D_00391B98.quantize[2], 255);
                    packed->flags_link = (packed->flags_link & 0xfff0) |
                                         (entry->marker != 0) | ((entry->flags & 7) << 1);
                    packed->x = x;
                    packed->y = y;
                    packed->z = z;
                }

                --end;
                *entry = *end;
            } else {
                ++entry;
            }
        }

        batch->count = end - batch->items;
    }

    D_00391B98.refreshed = 0;
}

/* Isolated link at LEVEL_01.REL 0x151470 with pinned / gnu-ee-trial:
 * 860 of 880 bytes, 213 differing words, first at +0x0.
 * Resolve aggregate copy and grid-base bindings with 151368 and the original
 * pool layout, then compare the same body at all 11 sites.
 */
