/* USA FRONTEND.REL [0x009340, 0x0098BC).
 * Pinned GCC links 1392 of 1404 bytes.
 * The first differing word starts at +0x0.
 * Recover the quadword save layout and the call schedule for the four vertex records.
 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct __attribute__((packed, aligned(4))) {
    u64 low;
    u64 high;
} Quadword;

typedef struct __attribute__((packed, aligned(4))) {
    u64 loops : 15;
    u64 end : 1;
    u64 reserved : 30;
    u64 enable_primitive : 1;
    u64 primitive : 11;
    u64 format : 2;
    u64 registers : 4;
    u64 register_list;
} GifTag;

typedef union {
    u128 raw;
    GifTag tag;
} TagStorage;

typedef struct {
    char pad[4];
    u32 *current;
    u32 *begin;
} DisplayList;

typedef struct {
    char pad[0x54];
    DisplayList *list;
} DisplayContext;

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    float x;
    float y;
    float z;
} PacketVertex;

extern DisplayContext db_dlist;
extern Quadword g_cntTag;
extern u8 D_0002B091;
extern u32 *D_0012308C;
extern void func_0071E0(int mode);
extern float cosf(float angle);
extern float sinf(float angle);
extern void *clear_point(void *dest, int value, u32 size) __asm__("memset");

void func_009340(float left_s, float top_t, float right_s, float bottom_t,
                 float angle, short x, short y, short width, short height,
                 u32 color0, u32 color1, u32 color2, u32 color3, u32 depth)
{
    Point corners[4];
    TagStorage tag;
    TagStorage packet_tag;
    DisplayList *list;
    PacketVertex *vertex;
    u32 *packet;
    float *uv;
    float center_x = (float)x;
    float center_y = (float)y;
    float half_width;
    float half_height;
    float sine;
    float cosine;
    int i;

    func_0071E0(0);
    tag.raw = 0;
    tag.tag.loops = 4;
    tag.tag.end = 1;
    tag.tag.enable_primitive = 1;
    tag.tag.primitive = ((u32)D_0002B091 << 6) | 0x11C;
    tag.tag.format = 0;
    tag.tag.registers = 3;
    tag.tag.register_list = 0x413;
    packet_tag = tag;

    *(Quadword *)db_dlist.list->begin = g_cntTag;
    packet = db_dlist.list->current;
    color0 = (color0 >> 1) & 0x7F7F7F7F;
    color1 = (color1 >> 1) & 0x7F7F7F7F;
    color2 = (color2 >> 1) & 0x7F7F7F7F;
    color3 = (color3 >> 1) & 0x7F7F7F7F;

    D_0012308C = packet;
    *packet = 0x01000404;
    *++D_0012308C = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0x6C018000;
    *(GifTag *)(packet + 4) = packet_tag.tag;
    packet += 8;

    D_0012308C = packet;
    *packet = 0x01000103;
    *++D_0012308C = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0x64048001;
    uv = (float *)(packet + 4);
    uv[0] = left_s;
    uv[3] = top_t;
    uv[1] = top_t;
    uv[2] = right_s;
    uv[4] = left_s;
    uv[6] = right_s;
    uv[7] = bottom_t;
    uv[5] = bottom_t;
    packet += 12;

    D_0012308C = packet;
    *packet = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0x6E048002;
    packet[4] = color0;
    packet[5] = color1;
    packet[6] = color2;
    packet[7] = color3;
    packet += 8;

    D_0012308C = packet;
    *packet = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0x68048003;
    vertex = (PacketVertex *)(packet + 4);

    cosine = cosf(angle);
    sine = sinf(angle);
    half_width = (float)(width >> 1);
    half_height = (float)(height >> 1);
    clear_point(&corners[0], 0, sizeof(Point));
    corners[0].x = -half_width;
    corners[0].y = -half_height;
    clear_point(&corners[1], 0, sizeof(Point));
    corners[1].x = half_width;
    corners[1].y = -half_height;
    clear_point(&corners[2], 0, sizeof(Point));
    corners[2].x = -half_width;
    corners[2].y = half_height;
    clear_point(&corners[3], 0, sizeof(Point));
    corners[3].x = half_width;
    corners[3].y = half_height;
    center_x += half_width;
    center_y += half_height;

    for (i = 0; i < 4; i++) {
        float dx = corners[i].x;
        float dy = corners[i].y;
        corners[i].x = center_x + (dx * cosine - dy * sine);
        corners[i].y = center_y + (dy * cosine + dx * sine);
        vertex[i].x = corners[i].x;
        vertex[i].y = corners[i].y;
        vertex[i].z = (float)depth;
    }

    packet = (u32 *)(vertex + 4);
    D_0012308C = packet;
    *packet = 0x01000404;
    *++D_0012308C = 0;
    *++D_0012308C = 0;
    *++D_0012308C = 0x17000000;
    ++D_0012308C;
    packet += 4;
    if ((u32)packet & 15)
        return;

    db_dlist.list->current = packet;
    list = db_dlist.list;
    *(unsigned short *)list->begin =
        (((char *)list->current - (char *)list->begin) >> 4) - 1;
    list->begin = list->current;
    list->current += 4;
}
