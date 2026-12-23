/* RAC5 role
 * Symbol: sceGsSetDefDBuff
 * Name: sceGsSetDefDBuff
 * Kind: recovered
 * Subsystem: Graphics / GS library
 * Confidence: high
 * Behavior: Fills a double buffer for one picture format and size: two
 *   display environments, two drawing environments and, when clearing is asked
 *   for, two clear packets for a screen centered at 2048. Each drawing packet
 *   gets a tag of 8 or 14 register pairs. In a field mode, or in interlaced
 *   frame mode with version 1, the first drawing buffer and the second display
 *   buffer are moved to half the depth buffer address, which is the start of
 *   the second frame.
 * Evidence: The boot symbol table names the function and its callees
 *   sceGsSetDefDispEnv, sceGsSetDefDrawEnv, sceGsSetDefClear and
 *   sceGszbufaddr. The mode word comes from sceGsGetGParam. The meaning of the
 *   last short of the mode record is taken from the types and is not shown by
 *   this code.
 * Scope: SCUS_976.15, BOOT 0x01E9C200, one placement
 */

/* USA boot 0x01E9C200, 664 bytes. */
typedef unsigned int Quadword __attribute__((mode(TI), aligned(16)));

struct GsGParam {
    short interMode;
    short outMode;
    short ffMode;
    short version;
};

union GsGParamView {
    struct GsGParam fields;
    unsigned long word;
};

union GsFramebuffer {
    unsigned long word;
    struct {
        unsigned int page : 9;
        unsigned int rest : 23;
        unsigned int high;
    } fields;
};

struct GsDispEnv {
    unsigned long pmode;
    unsigned long smode2;
    union GsFramebuffer dispfb;
    unsigned long display;
    unsigned long bgcolor;
};

struct GsDrawEnv1 {
    union GsFramebuffer frame1;
    unsigned long frame1addr;
    unsigned long zbuf1;
    unsigned long zbuf1addr;
    unsigned long xyoffset1;
    unsigned long xyoffset1addr;
    unsigned long scissor1;
    unsigned long scissor1addr;
    unsigned long prmodecont;
    unsigned long prmodecontaddr;
    unsigned long colclamp;
    unsigned long colclampaddr;
    unsigned long dthe;
    unsigned long dtheaddr;
    unsigned long test1;
    unsigned long test1addr;
};

struct GsClearEnv {
    unsigned long registers[12];
};

union GifTag {
    Quadword raw;
    struct {
        unsigned long loops : 15;
        unsigned long end : 1;
        unsigned long reserved : 44;
        unsigned long register_count : 4;
        unsigned long register_id : 4;
        unsigned long unused : 60;
    } bits;
};

struct GsDoubleBuffer {
    struct GsDispEnv display[2];
    struct {
        union GifTag tag;
        struct GsDrawEnv1 draw;
        struct GsClearEnv clear;
    } packet[2];
};

extern void *sceGsGetGParam(void);
extern void sceGsSetDefDispEnv(struct GsDispEnv *disp, short psm, short width,
                              short height, short x, short y);
extern int sceGsSetDefDrawEnv(struct GsDrawEnv1 *draw, short psm, short width,
                             short height, short ztest, short zpsm);
extern int sceGsSetDefClear(struct GsClearEnv *clear, short ztest,
                           short x, short y, short width, short height,
                           unsigned char r, unsigned char g, unsigned char b,
                           unsigned char a, unsigned int z);
extern short sceGszbufaddr(short psm, short width, short height);

void sceGsSetDefDBuff(struct GsDoubleBuffer *buffer, short psm, short width,
                     short height, short ztest, short zpsm, short clear)
{
    union GsGParamView *parameters = sceGsGetGParam();
    short x;
    short y;
    int page;

    sceGsSetDefDispEnv(&buffer->display[0], psm, width, height, 0, 0);
    sceGsSetDefDispEnv(&buffer->display[1], psm, width, height, 0, 0);
    sceGsSetDefDrawEnv(&buffer->packet[0].draw, psm, width, height, ztest, zpsm);
    sceGsSetDefDrawEnv(&buffer->packet[1].draw, psm, width, height, ztest, zpsm);
    if (clear != 0) {
        x = 2048 - (width >> 1);
        y = 2048 - (height >> 1);
        sceGsSetDefClear(&buffer->packet[0].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
        sceGsSetDefClear(&buffer->packet[1].clear, ztest, x, y, width, height,
                         0, 0, 0, 0, 0);
    }

    buffer->packet[0].tag.raw = 0;
    buffer->packet[1].tag.raw = 0;
    buffer->packet[0].tag.bits.loops = clear ? 14 : 8;
    buffer->packet[0].tag.bits.end = 1;
    buffer->packet[0].tag.bits.register_count = 1;
    buffer->packet[0].tag.bits.register_id = 14;
    buffer->packet[1].tag.bits.loops = clear ? 14 : 8;
    buffer->packet[1].tag.bits.end = 1;
    buffer->packet[1].tag.bits.register_count = 1;
    buffer->packet[1].tag.bits.register_id = 14;

    page = sceGszbufaddr(psm, width, height);
    if ((parameters->word & 0x0000FFFF0000FFFFUL) == 0x0000000100000001UL ||
        parameters->fields.interMode == 0) {
        int half = page >> 1;

        buffer->display[1].dispfb.fields.page = (short)half;
        buffer->packet[0].draw.frame1.fields.page = half;
    }
}
