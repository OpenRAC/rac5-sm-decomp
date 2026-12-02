/*
 * USA boot interval [0x01E9C200, 0x01E9C498).
 * The isolated SN link with sdk991111 emits 652 of 664 body bytes.
 * 44 word positions differ, starting at +0x15C.
 * Revisit framebuffer page field widths and the lifetime of the second
 * display tag word.
 */

/* Build both display, draw and optional clear environments. */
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
        unsigned long page : 9;
        unsigned long rest : 55;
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
    short page;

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
    buffer->packet[1].tag.bits.loops = clear ? 14 : 8;
    buffer->packet[0].tag.bits.end = 1;
    buffer->packet[1].tag.bits.end = 1;
    buffer->packet[0].tag.bits.register_count = 1;
    buffer->packet[1].tag.bits.register_count = 1;
    buffer->packet[0].tag.bits.register_id = 14;
    buffer->packet[1].tag.bits.register_id = 14;

    page = sceGszbufaddr(psm, width, height);
    if ((parameters->word & 0x0000FFFF0000FFFFUL) == 0x0000000100000001UL ||
        parameters->fields.interMode == 0) {
        buffer->packet[0].draw.frame1.fields.page = page >> 1;
        buffer->display[1].dispfb.fields.page = (short)(page >> 1);
    }
}
