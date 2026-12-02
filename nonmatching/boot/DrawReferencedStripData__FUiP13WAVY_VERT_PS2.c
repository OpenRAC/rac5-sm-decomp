/*
 * USA boot interval [0x01E7F500, 0x01E7F7F0).
 * The isolated SN link with pinned emits 628 of 752 body bytes.
 * 185 word positions differ, starting at +0x0.
 * Find a measured C aggregate representation and route for the dynamically
 * built 128-bit packet values.
 */

/* Send a strip to VU memory with a DMA reference to the vertices. */
typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

typedef struct WAVY_VERT_PS2 {
    unsigned char data[0x30];
} WAVY_VERT_PS2;

typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    unsigned int *start;
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

extern DLIB_DISPLIST *g_displist;
extern DLIB_GIFTAG g_cntTag;

union StripGifTag {
    Quadword raw;
    DLIB_GIFTAG packet;
    struct {
        unsigned long header;
        unsigned long registers;
    } fields;
};

union StripDmaReference {
    Quadword raw;
    struct {
        unsigned int tag;
        WAVY_VERT_PS2 *address;
        unsigned int vif_code[2];
    } fields;
};

extern unsigned int *D_01F70AC0;
extern void SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

void DrawReferencedStripData__FUiP13WAVY_VERT_PS2(unsigned int count,
                                                 WAVY_VERT_PS2 *vertices)
{
    DLIB_DISPLIST *dl = g_displist;
    union StripGifTag gif;
    union StripDmaReference ref;
    unsigned int *packet;
    unsigned int qwc;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(11);
    if (count > 40) {
        DrawReferencedStripData__FUiP13WAVY_VERT_PS2(count - 38, vertices + 38);
        count = 40;
    }

    /* Triangle strip prim with EOP, PRE and three packed registers. */
    gif.raw = 0;
    gif.fields.header = (count & 0x7FFF) | 0x30AE400000008000UL;
    gif.fields.registers = 0x413;

    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    packet = dl->cur;
    D_01F70AC0 = packet;
    *D_01F70AC0 = 0x00100404;
    packet += 4;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = 0x6C018000;
    *(DLIB_GIFTAG *)packet = gif.packet;

    qwc = count * 3;
    packet += 4;
    D_01F70AC0 = packet;
    *D_01F70AC0 = 0x00100404;
    packet += 4;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = (qwc << 16) | 0x6C008001;
    dl->cur = packet;
    *(unsigned short *)dl->begin = ((packet - dl->begin) >> 2) - 1;
    dl->begin = dl->cur;
    dl->cur += 4;

    ref.fields.tag = 0x30000000 | qwc;
    ref.fields.address = vertices;
    ref.fields.vif_code[0] = 0;
    ref.fields.vif_code[1] = 0;
    *(Quadword *)dl->begin = ref.raw;
    dl->begin = dl->cur;
    dl->cur += 4;

    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    packet = dl->cur;
    D_01F70AC0 = packet;
    *D_01F70AC0 = 0x00100404;
    packet += 4;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = 0;
    *++D_01F70AC0 = 0x17000000;
    ++D_01F70AC0;
    dl->cur = packet;
    *(unsigned short *)dl->begin = ((packet - dl->begin) >> 2) - 1;
    dl->begin = dl->cur;
    dl->cur += 4;
}
