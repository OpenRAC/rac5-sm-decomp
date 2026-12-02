/* USA LEVEL_01.REL:0x0A53C0.
 * Pinned GNU EE links 1160 of 1168 bytes at the representative placement.
 * First difference at byte 36. Numbered modules use local primitive-state
 * and packet-cursor storage. Retry with the original GIF tag construction,
 * vertex lifetimes and independent local bindings. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    u32 word[4];
} Qword;

typedef struct {
    u8 unused0[4];
    u32 *current;
    u32 *begin;
} DisplayList;

typedef struct {
    u8 unused0[0x54];
    DisplayList *list;
} DisplayContext;

typedef struct {
    u64 nloop : 15;
    u64 eop : 1;
    u64 reserved : 30;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
    u64 regs;
} GifTag;

typedef union {
    u128 bits;
    GifTag fields;
    Qword words;
} TagValue;

extern DisplayContext db_dlist;
extern Qword g_cntTag[];
extern u8 D_001F67B1;
extern u32 *D_002B3418;
extern int func_0A1D08(int mode);

void func_0A53C0(short x, short y, short width, short height, u32 color, u32 depth)
{
    DisplayContext *context = &db_dlist;
    DisplayList *list;
    u32 *packet;
    float *vertex;
    u32 pixel_color;
    u16 left = (u16)x;
    u16 top = (u16)y;
    TagValue tag;
    TagValue packet_tag;

    func_0A1D08(0);
    tag.bits = 0;
    tag.fields.nloop = 4;
    tag.fields.eop = 1;
    tag.fields.pre = 1;
    tag.fields.prim = (D_001F67B1 << 6) | 0x10c;
    tag.fields.nreg = 3;
    tag.fields.regs = 0x413;
    packet_tag.bits = tag.bits;

    *(Qword *)context->list->begin = g_cntTag[0];
    packet = context->list->current;
    pixel_color = ((color >> 1) & 0x7f000000u) | (color & 0xffffffu);

    D_002B3418 = packet;
    *packet = 0x01000404;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0x6c018000;
    packet += 4;
    *(Qword *)packet = packet_tag.words;
    packet += 4;

    D_002B3418 = packet;
    *packet = 0x01000103;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0x6e048002;
    packet += 4;
    packet[0] = pixel_color;
    packet[1] = pixel_color;
    packet[3] = pixel_color;
    packet[2] = pixel_color;
    packet += 4;

    D_002B3418 = packet;
    *packet = 0;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0x68048003;
    vertex = (float *)(packet + 4);
    vertex[0] = (float)left;
    vertex[1] = (float)top;
    vertex[2] = (float)depth;
    vertex += 3;
    vertex[0] = (float)(left + width);
    vertex[1] = (float)top;
    vertex[2] = (float)depth;
    vertex += 3;
    vertex[0] = (float)left;
    vertex[1] = (float)(top + height);
    vertex[2] = (float)depth;
    vertex += 3;
    vertex[0] = (float)(left + width);
    vertex[1] = (float)(top + height);
    vertex[2] = (float)depth;

    packet = (u32 *)(vertex + 3);
    D_002B3418 = packet;
    *packet = 0x01000404;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0;
    *++D_002B3418 = 0x17000000;
    ++D_002B3418;

    context->list->current = packet + 4;
    list = context->list;
    *(u16 *)list->begin = (((char *)list->current - (char *)list->begin) >> 4) - 1;
    list->begin = list->current;
    list->current += 4;
}
