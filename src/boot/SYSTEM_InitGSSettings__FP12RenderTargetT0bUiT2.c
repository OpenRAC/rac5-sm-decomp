/* RAC5 role
 * Symbol: SYSTEM_InitGSSettings__FP12RenderTargetT0bUiT2
 * Name: SYSTEM_InitGSSettings
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: Prepares the video output. It chooses a picture width of 640 for
 *   progressive output and 512 otherwise, forces 512 lines in mode 3, resets
 *   the graphics synthesizer, optionally clears both buffers, and fills
 *   g_GSSettings with the packets that copy and blend the drawn picture to the
 *   shown one and with the display registers. An unsupported width ends the
 *   program.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. sceGsResetGraph, sceGsSetDefDBuff and sceGsPutDrawEnv do the
 *   hardware setup; the tag and register numbers beside each group (0x4C,
 *   0x18, 0x4E, 0x40, 0x47, 0x42) identify the register layouts. The purpose
 *   of the field at 0x1D4 and of the value 0x5F0 is not known.
 * Scope: SCUS_976.15, BOOT 0x01E830E8, one placement
 */

/* USA boot 0x01E830E8, 3256 bytes. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long u64;

/* Register layouts of the PlayStation 2 graphics synthesizer. */
typedef struct {
    u64 nloop : 15;
    u64 eop : 1;
    u64 pad16 : 30;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
} GifTag;

typedef struct {
    u64 fbp : 9;
    u64 pad09 : 7;
    u64 fbw : 6;
    u64 pad22 : 2;
    u64 psm : 6;
    u64 pad30 : 2;
    u64 fbmsk : 32;
} GsFrame;

typedef struct {
    u64 ofx : 16;
    u64 pad16 : 16;
    u64 ofy : 16;
    u64 pad48 : 16;
} GsXyOffset;

typedef struct {
    u64 zbp : 9;
    u64 pad09 : 15;
    u64 psm : 4;
    u64 pad28 : 4;
    u64 zmsk : 1;
    u64 pad33 : 31;
} GsZbuf;

typedef struct {
    u64 scax0 : 11;
    u64 pad11 : 5;
    u64 scax1 : 11;
    u64 pad27 : 5;
    u64 scay0 : 11;
    u64 pad43 : 5;
    u64 scay1 : 11;
    u64 pad59 : 5;
} GsScissor;

typedef struct {
    u64 ate : 1;
    u64 atst : 3;
    u64 aref : 8;
    u64 afail : 2;
    u64 date : 1;
    u64 datm : 1;
    u64 zte : 1;
    u64 ztst : 2;
    u64 pad19 : 45;
} GsTest;

typedef struct {
    u64 ac : 1;
    u64 pad01 : 63;
} GsPrmodeCont;

typedef struct {
    u64 a : 2;
    u64 b : 2;
    u64 c : 2;
    u64 d : 2;
    u64 pad08 : 24;
    u64 fix : 8;
    u64 pad40 : 24;
} GsAlpha;

typedef struct {
    u64 en1 : 1;
    u64 en2 : 1;
    u64 crtmd : 3;
    u64 mmod : 1;
    u64 amod : 1;
    u64 slbg : 1;
    u64 alp : 8;
    u64 pad16 : 16;
    u64 pad32 : 32;
} GsPmode;

typedef struct {
    u64 fbp : 9;
    u64 fbw : 6;
    u64 psm : 5;
    u64 pad20 : 12;
    u64 dbx : 11;
    u64 dby : 11;
    u64 pad54 : 10;
} GsDispFb;

typedef struct {
    u64 dx : 12;
    u64 dy : 11;
    u64 magh : 4;
    u64 magv : 2;
    u64 pad29 : 3;
    u64 dw : 12;
    u64 dh : 11;
    u64 pad55 : 9;
} GsDisplay;

typedef struct {
    int r, g, b, a;
    float s, t;
    int pad18, pad1c;
    int x0, y0, z0, w0;
    float s1, t1;
    int pad38, pad3c;
    int x1, y1, z1, w1;
} GsSprite;

typedef struct {
    GifTag tag;                 /* 0x000 */
    u64 tag_registers;
    GsFrame frame;              /* 0x010 */
    u64 frame_id;
    GsXyOffset offset;          /* 0x020 */
    u64 offset_id;
    GsZbuf zbuf;                /* 0x030 */
    u64 zbuf_id;
    GsScissor scissor;          /* 0x040 */
    u64 scissor_id;
    GsTest test;                /* 0x050 */
    u64 test_id;
    GsPrmodeCont prmode;        /* 0x060 */
    u64 prmode_id;
    GifTag draw_tag;            /* 0x070 */
    u64 draw_registers;
    GsAlpha draw_alpha;         /* 0x080 */
    u64 draw_alpha_id;
    GsTest draw_test;           /* 0x090 */
    u64 draw_test_id;
    GsSprite draw;              /* 0x0A0 */
    GsTest draw_end;            /* 0x0F0 */
    u64 draw_end_id;
    GifTag blend_tag;           /* 0x100 */
    u64 blend_registers;
    GsAlpha blend_alpha;        /* 0x110 */
    u64 blend_alpha_id;
    GsTest blend_test;          /* 0x120 */
    u64 blend_test_id;
    GsSprite blend;             /* 0x130 */
    GsTest blend_end;           /* 0x180 */
    u64 blend_end_id;
    GsPmode pmode;              /* 0x190 */
    GsDispFb dispfb1;           /* 0x198 */
    GsDisplay display1;         /* 0x1A0 */
    GsDispFb dispfb2;           /* 0x1A8 */
    GsDisplay display2;         /* 0x1B0 */
    u64 background;             /* 0x1B8 */
    int display_page;           /* 0x1C0 */
    int draw_page;              /* 0x1C4 */
    int depth_page;             /* 0x1C8 */
    int field1cc;               /* 0x1CC */
    int depth_clear;            /* 0x1D0 */
    int field1d4;               /* 0x1D4 */
} GsSettings;

typedef struct {
    u32 base;
    u32 depth_base;
    u16 width;
    u16 height;
    u32 field0c;
    u32 format;
} RenderTarget;

typedef struct {
    u64 display[2][5];
    u64 environment[2][30];
} GsDoubleBuffer;

extern GsSettings g_GSSettings;

extern void sceGsResetGraph(short mode, short interlace, short output, short field);
extern void sceGsSetDefDBuff(GsDoubleBuffer *buffer, short psm, short width, short height, short test, short depth_psm, short clear);
extern void FlushCache(int operation);
extern int sceGsSyncV(int mode);
extern int sceGsPutDrawEnv(u64 *environment);
extern int sceGsSyncPath(int mode, int timeout);
extern void exit(int code);

void SYSTEM_InitGSSettings__FP12RenderTargetT0bUiT2(RenderTarget *display, RenderTarget *draw, int progressive, u32 mode, int clear)
{
    GsDoubleBuffer buffers;
    GsSettings *gs = &g_GSSettings;
    u32 format = display->format;
    u32 depth_format = 0x31;
    int magnification;

    if (mode == 3) {
        progressive = 0;
        display->width = 512;
        display->height = 512;
    } else {
        display->width = progressive ? 640 : 512;
    }
    if (progressive)
        sceGsResetGraph(0, 0, 0x50, 1);
    else
        sceGsResetGraph(0, 1, mode, 0);

    if (clear) {
        sceGsSetDefDBuff(&buffers, 0, 640, 448, 2, 0x31, 1);
        FlushCache(0);
        sceGsSyncV(0);
        sceGsPutDrawEnv(buffers.environment[0]);
        sceGsSyncPath(0, 0);
        sceGsPutDrawEnv(buffers.environment[1]);
        sceGsSyncPath(0, 0);
    }

    switch (display->width) {
    case 256:
        magnification = 9;
        break;
    case 320:
        magnification = 7;
        break;
    case 384:
        magnification = 6;
        break;
    case 512:
        magnification = 4;
        break;
    case 640:
        magnification = 3;
        break;
    default:
        exit(0);
    }

    gs->field1d4 = 1;
    switch (depth_format) {
    case 0x30:
        gs->depth_clear = -1;
        break;
    case 0x31:
        gs->depth_clear = 0xFFFFFF;
        break;
    case 0x32:
    case 0x3A:
        gs->depth_clear = 0xFFFF;
        break;
    default:
        exit(0);
    }

    gs->display_page = display->base >> 13;
    gs->draw_page = draw->base >> 13;
    gs->depth_page = draw->depth_base >> 13;
    gs->field1cc = 0x5F0;

    gs->tag.nloop = 6;
    gs->tag.eop = 0;
    gs->tag.pre = 0;
    gs->tag.prim = 0;
    gs->tag.flg = 0;
    gs->tag.nreg = 1;
    gs->tag_registers = 0xE;

    gs->frame_id = 0x4C;
    gs->frame.fbp = display->base;
    gs->frame.fbw = display->width >> 6;
    gs->frame.psm = format;
    gs->frame.fbmsk = 0;

    gs->offset_id = 0x18;
    gs->offset.ofx = (2048 - (display->width >> 1)) << 4;
    gs->offset.ofy = (2048 - (display->height >> 1)) << 4;

    gs->zbuf_id = 0x4E;
    gs->zbuf.zbp = gs->depth_page;
    gs->zbuf.psm = 1;
    gs->zbuf.zmsk = 0;

    gs->scissor_id = 0x40;
    gs->scissor.scax0 = 0;
    gs->scissor.scax1 = display->width - 1;
    gs->scissor.scay0 = 0;
    gs->scissor.scay1 = display->height - 1;

    gs->test_id = 0x47;
    gs->test.ate = 0;
    gs->test.atst = 1;
    gs->test.aref = 0x3F;
    gs->test.afail = 0;
    gs->test.date = 0;
    gs->test.datm = 0;
    gs->test.zte = 1;
    gs->test.ztst = 2;

    gs->prmode_id = 0x1A;
    gs->prmode.ac = 1;

    gs->draw_tag.nloop = 1;
    gs->draw_tag.eop = 0;
    gs->draw_tag.pre = 1;
    gs->draw_tag.prim = 0x56;
    gs->draw_tag.flg = 0;
    gs->draw_tag.nreg = 7;
    gs->draw_registers = 0xE52521EE;

    gs->draw_alpha_id = 0x42;
    gs->draw_alpha.a = 0;
    gs->draw_alpha.b = 1;
    gs->draw_alpha.c = 2;
    gs->draw_alpha.d = 1;
    gs->draw_alpha.pad08 = 0;
    gs->draw_alpha.fix = 0x80;
    gs->draw_alpha.pad40 = 0;

    gs->draw_test_id = 0x47;
    gs->draw_test.ate = 0;
    gs->draw_test.atst = 0;
    gs->draw_test.aref = 0;
    gs->draw_test.afail = 0;
    gs->draw_test.date = 0;
    gs->draw_test.datm = 0;
    gs->draw_test.zte = 1;
    gs->draw_test.ztst = 1;

    gs->draw.r = 0x80;
    gs->draw.g = 0x80;
    gs->draw.b = 0x80;
    gs->draw.a = 0x80;
    gs->draw.s = 0.0009765625f;
    gs->draw.t = 0.0009765625f;
    gs->draw.pad18 = 0;
    gs->draw.pad1c = 0;
    gs->draw.x0 = (2048 - (display->width >> 1)) << 4;
    gs->draw.y0 = (2048 - (display->height >> 1)) << 4;
    gs->draw.z0 = 0;
    gs->draw.w0 = 0;
    gs->draw.s1 = 1.0009765625f;
    gs->draw.t1 = 0.8134765625f;
    gs->draw.pad38 = 0;
    gs->draw.pad3c = 0;
    gs->draw.x1 = (2048 + (display->width >> 1)) << 4;
    gs->draw.y1 = (2048 + (display->height >> 1)) << 4;
    gs->draw.z1 = 0;
    gs->draw.w1 = 0;

    gs->draw_end_id = 0x47;
    gs->draw_end.ate = 0;
    gs->draw_end.atst = 0;
    gs->draw_end.aref = 0;
    gs->draw_end.afail = 0;
    gs->draw_end.date = 0;
    gs->draw_end.datm = 0;
    gs->draw_end.zte = 1;
    gs->draw_end.ztst = 2;

    gs->blend_tag.nloop = 1;
    gs->blend_tag.eop = 1;
    gs->blend_tag.pre = 1;
    gs->blend_tag.prim = 0x56;
    gs->blend_tag.flg = 0;
    gs->blend_tag.nreg = 7;
    gs->blend_registers = 0xE52521EE;

    gs->blend_alpha_id = 0x42;
    gs->blend_alpha.a = 0;
    gs->blend_alpha.b = 1;
    gs->blend_alpha.c = 2;
    gs->blend_alpha.d = 1;
    gs->blend_alpha.pad08 = 0;
    gs->blend_alpha.fix = 0x40;
    gs->blend_alpha.pad40 = 0;

    gs->blend_test_id = 0x47;
    gs->blend_test.ate = 0;
    gs->blend_test.atst = 0;
    gs->blend_test.aref = 0;
    gs->blend_test.afail = 0;
    gs->blend_test.date = 0;
    gs->blend_test.datm = 0;
    gs->blend_test.zte = 1;
    gs->blend_test.ztst = 1;

    gs->blend.r = 0x80;
    gs->blend.g = 0x80;
    gs->blend.b = 0x80;
    gs->blend.a = 0x50;
    gs->blend.s = 0.0009765625f;
    gs->blend.t = 0.001953125f;
    gs->blend.pad18 = 0;
    gs->blend.pad1c = 0;
    gs->blend.x0 = (2048 - (display->width >> 1)) << 4;
    gs->blend.y0 = (2048 - (display->height >> 1)) << 4;
    gs->blend.z0 = 0;
    gs->blend.w0 = 0;
    gs->blend.s1 = 1.0009765625f;
    gs->blend.t1 = 0.814453125f;
    gs->blend.pad38 = 0;
    gs->blend.pad3c = 0;
    gs->blend.x1 = (2048 + (display->width >> 1)) << 4;
    gs->blend.y1 = (2048 + (display->height >> 1)) << 4;
    gs->blend.z1 = 0;
    gs->blend.w1 = 0;

    gs->blend_end_id = 0x47;
    gs->blend_end.ate = 0;
    gs->blend_end.atst = 0;
    gs->blend_end.aref = 0;
    gs->blend_end.afail = 0;
    gs->blend_end.date = 0;
    gs->blend_end.datm = 0;
    gs->blend_end.zte = 1;
    gs->blend_end.ztst = 2;

    gs->pmode.en1 = 0;
    gs->pmode.en2 = 1;
    gs->pmode.crtmd = 0;
    gs->pmode.mmod = 1;
    gs->pmode.amod = 0;
    gs->pmode.slbg = 0;
    gs->pmode.alp = 0;
    gs->pmode.pad16 = 0;

    gs->dispfb1.fbp = display->base;
    gs->dispfb1.fbw = (display->width >> 6) & 0x3F;
    gs->dispfb1.psm = 0;
    gs->dispfb1.dbx = 0;
    gs->dispfb1.dby = 0;
    if (progressive) {
        gs->display1.dx = 0x132;
        gs->display1.dy = 0x32;
        gs->display1.magh = 1;
        gs->display1.magv = 0;
        gs->display1.dw = 0x4FF;
        gs->display1.dh = display->height - 1;
    } else {
        gs->display1.dx = 0x290;
        gs->display1.dy = 0x32;
        gs->display1.magh = magnification;
        gs->display1.magv = 0;
        gs->display1.dw = 0x9FF;
        gs->display1.dh = display->height - 1;
    }

    gs->dispfb2.fbp = display->base;
    gs->dispfb2.fbw = (display->width >> 6) & 0x3F;
    gs->dispfb2.psm = 0;
    gs->dispfb2.dbx = 0;
    gs->dispfb2.dby = 0;
    if (progressive) {
        gs->display2.dx = 0x132;
        gs->display2.dy = 0x32;
        gs->display2.magh = 1;
        gs->display2.magv = 0;
        gs->display2.dw = 0x4FF;
        gs->display2.dh = display->height - 1;
    } else {
        gs->display2.dx = 0x290;
        gs->display2.dy = 0x32;
        gs->display2.magh = magnification;
        gs->display2.magv = 0;
        gs->display2.dw = 0x9FF;
        gs->display2.dh = display->height - 1;
    }
    gs->background = 0;
}
