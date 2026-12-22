/* RAC5 role
 * Symbol: func_000508
 * Name: AppendImageUpload
 * Kind: descriptive
 * Subsystem: Graphics / GS packets
 * Confidence: high
 * Behavior: Appends to a packet cursor the DMA and GIF tags that upload an
 *   image to GS memory: first the four transfer registers with the target
 *   address, a position 56 lines high per slot and the image size limited to
 *   448 lines, then the image data. The data is referenced in blocks of at
 *   most 32767 quadwords, and the last block's tag is marked as the end; the
 *   cursor is left after the last tag.
 * Evidence: The register numbers 0x50 to 0x53 written next to the values are
 *   the GS transfer registers, 0x10 and 0x30 are DMA tag ids, and 2 is the
 *   image format of the GIF tag. No call is made.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x000508, LEVEL_01.REL + 0x0255B0,
 *   LEVEL_02.REL + 0x025E88 and 18 more placements of this source; 21 complete
 *   USA placements share this behavior
 */

/* FRONTEND.REL:0x000508 */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    unsigned short qwc;
    unsigned char pad_02;
    unsigned char id;
    unsigned int address;
    int pad_08[2];
} DmaTag;

typedef union {
    u128 quad;
    struct {
        unsigned long nloop : 15;
        unsigned long eop : 1;
        unsigned long pad_16 : 30;
        unsigned long pre : 1;
        unsigned long prim : 11;
        unsigned long flg : 2;
        unsigned long nreg : 4;
        unsigned long regs0 : 4;
        unsigned long pad_68 : 60;
    } bits;
} GifTag;

typedef struct {
    DmaTag *cursor;
} Packet;

static __inline__ void AddTag(Packet *packet, int qwc, int id, unsigned int address)
{
    packet->cursor->id = id;
    packet->cursor->address = address;
    packet->cursor->qwc = qwc;
}

static __inline__ int Min(int a, int b)
{
    return b < a ? b : a;
}

void func_000508(Packet *packet, unsigned int target, int slot, unsigned int data, unsigned int width, unsigned int height)
{
    unsigned long *words;
    GifTag *gif;
    int left;

    AddTag(packet, 5, 0x10, 0);
    if (height > 448)
        height = 448;
    left = (width * height) >> 2;
    words = (unsigned long *)packet->cursor;
    packet->cursor += 6;
    gif = (GifTag *)(words + 2);
    gif->quad = 0;
    gif->bits.nloop = 4;
    gif->bits.nreg = 1;
    gif->bits.regs0 = 14;
    words[4] = ((unsigned long)target << 32) | (8L << 48);
    words[5] = 0x50;
    words[6] = (unsigned long)(slot * 56) << 48;
    words[7] = 0x51;
    words[8] = (unsigned long)width | ((unsigned long)height << 32);
    words[9] = 0x52;
    words[10] = 0;
    words[11] = 0x53;
    while (left != 0) {
        int count = Min(left, 0x7FFF);
        GifTag *image;

        AddTag(packet, 1, 0x10, 0);
        image = (GifTag *)(packet->cursor + 1);
        packet->cursor += 2;
        image->quad = 0;
        image->bits.nloop = count;
        image->bits.flg = 2;
        image->bits.eop = count == left;
        left -= count;
        AddTag(packet, count, 0x30, data);
        data += count * 16;
        packet->cursor++;
    }
}
