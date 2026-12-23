/* RAC5 role
 * Symbol: SYSTEM_SwapFrame__FP10GSSettingsiiibUi
 * Name: SYSTEM_SwapFrame
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: Copies the back buffer to the front buffer and prepares the next
 *   frame. It scales the colour channels to half range with 127 taken as 128,
 *   writes the corners and texture coordinates of the copy rectangles (moved
 *   by 64 units of height when the shift flag is set), sends one packet that
 *   draws into the front buffer and a second one that selects the drawing
 *   buffer, and writes the display registers. When the video format or the
 *   progressive flag has changed since the last call it sets up the graphics
 *   settings again.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. gRT_FrontBuffer and gRT_BackBuffer give the sizes, the writes at
 *   0x12000000 to 0x120000B0 are the display registers of the graphics chip,
 *   and UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG sends the packet. The first three
 *   integer parameters are not read; the use of the second rectangle set is
 *   not established.
 * Scope: SCUS_976.15, BOOT 0x01E84128, one placement
 */

/* USA boot 0x01E84128, 1644 bytes. */
typedef struct {
    unsigned int buffer;
    unsigned int next;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long pad16 : 30;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs;
} GifTag;

typedef struct {
    unsigned long fbp : 9;
    unsigned long pad09 : 7;
    unsigned long fbw : 6;
    unsigned long pad22 : 2;
    unsigned long psm : 6;
    unsigned long pad30 : 2;
    unsigned long fbmsk : 32;
    unsigned long address;
} FrameReg;

typedef struct {
    unsigned long ofx : 16;
    unsigned long pad16 : 16;
    unsigned long ofy : 16;
    unsigned long pad48 : 16;
    unsigned long address;
} OffsetReg;

typedef struct {
    unsigned long scax0 : 11;
    unsigned long pad11 : 5;
    unsigned long scax1 : 11;
    unsigned long pad27 : 5;
    unsigned long scay0 : 11;
    unsigned long pad43 : 5;
    unsigned long scay1 : 11;
    unsigned long pad59 : 5;
    unsigned long address;
} ScissorReg;

typedef struct {
    unsigned long abcd : 8;
    unsigned long pad08 : 24;
    unsigned long fix : 8;
    unsigned long pad40 : 24;
    unsigned long address;
} AlphaReg;

typedef struct {
    unsigned long value;
    unsigned long address;
} OtherReg;

typedef struct {
    unsigned long fbp : 9;
    unsigned long fbw : 6;
    unsigned long psm : 5;
    unsigned long pad20 : 12;
    unsigned long dbx : 11;
    unsigned long dby : 11;
    unsigned long pad54 : 10;
} DispFb;

typedef struct {
    unsigned int color[4];
    float uv0[4];
    unsigned int pos0[4];
    float uv1[4];
    unsigned int pos1[4];
} CopyRect;

typedef struct {
    GifTag setup_tag;           /* 0x000 */
    FrameReg frame;             /* 0x010 */
    OffsetReg offset;           /* 0x020 */
    OtherReg zbuf;              /* 0x030 */
    ScissorReg scissor;         /* 0x040 */
    OtherReg test;              /* 0x050 */
    OtherReg prmodecont;        /* 0x060 */
    GifTag copy_tag;            /* 0x070 */
    AlphaReg copy_alpha;        /* 0x080 */
    OtherReg copy_test;         /* 0x090 */
    CopyRect copy;              /* 0x0A0 */
    OtherReg blend_test0;       /* 0x0F0 */
    GifTag blend_tag;           /* 0x100 */
    AlphaReg blend_alpha;       /* 0x110 */
    OtherReg blend_test1;       /* 0x120 */
    CopyRect blend;             /* 0x130 */
    OtherReg last_test;         /* 0x180 */
    unsigned long pmode;        /* 0x190 */
    DispFb dispfb2;             /* 0x198 */
    unsigned long display2;     /* 0x1A0 */
    DispFb dispfb1;             /* 0x1A8 */
    unsigned long display1;     /* 0x1B0 */
    unsigned long bgcolor;      /* 0x1B8 */
    unsigned int front_base;    /* 0x1C0 */
    unsigned int draw_base;     /* 0x1C4 */
    unsigned int depth_base;    /* 0x1C8 */
} GSSettings;

#define SET_QUAD(quad, x, y, z, w) ((quad)[0] = (x), (quad)[1] = (y), (quad)[2] = (z), (quad)[3] = (w))

extern int g_videoFormat;
extern unsigned char g_bProgressive;
extern RenderTarget gRT_FrontBuffer;
extern RenderTarget gRT_BackBuffer;
/* two values kept between calls, each with its first-use flag */
extern int D_01F77930;
extern struct {
    int done;
} D_01F77934;
extern unsigned char D_01F77938;
extern struct {
    int done;
} D_01F7793C;

extern void FlushCache(int);
extern void UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG(void *);
extern int customGsSyncPath__FiUs(int, unsigned short);
extern void SYSTEM_InitGSSettings__FP12RenderTargetT0bUiT2(RenderTarget *, RenderTarget *, int, int, int);

static inline unsigned int ExpandHalf(unsigned int channel)
{
    if (channel == 127)
        channel = 128;
    return channel;
}

void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(GSSettings *gs, int frame, int field, int half, int shift, unsigned int color)
{
    float offset_u = 0.0f;
    float offset_v = 0.0f;
    float offset_y;
    float u;
    float v;
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int a;

    if (g_bProgressive)
        offset_u = 0.5f;
    u = 1.0f / gRT_BackBuffer.width * offset_u;
    v = gRT_BackBuffer.height * 0.001953125f / gRT_BackBuffer.height * offset_v;
    offset_y = 0.0f;
    if (shift)
        offset_y = 64.0f;

    r = ExpandHalf((color >> 1) & 127);
    g = ExpandHalf((color >> 9) & 127);
    b = ExpandHalf((color >> 17) & 127);
    a = ExpandHalf(color >> 25);

    gs->copy_alpha.fix = a;
    gs->blend_alpha.fix = a >> 1;
    SET_QUAD(gs->copy.color, r, g, b, 128);
    SET_QUAD(gs->blend.color, r, g, b, 128);

    SET_QUAD(gs->copy.uv0, u, v, 0.0f, 0.0f);
    SET_QUAD(gs->copy.pos0, (2048 - (gRT_FrontBuffer.width >> 1)) << 4, (unsigned int)(((float)(2048 - (gRT_FrontBuffer.height >> 1)) + offset_y) * 16.0f), 0, 0);
    SET_QUAD(gs->copy.uv1, u + 1.0f, gRT_BackBuffer.height * 0.001953125f + v, 0.0f, 0.0f);
    SET_QUAD(gs->copy.pos1, ((gRT_FrontBuffer.width >> 1) + 2048) << 4, (unsigned int)(((float)((gRT_FrontBuffer.height >> 1) + 2048) - offset_y) * 16.0f), 0, 0);

    SET_QUAD(gs->blend.uv0, u, v + gRT_BackBuffer.height * 0.001953125f / gRT_BackBuffer.height, 0.0f, 0.0f);
    SET_QUAD(gs->blend.pos0, (2048 - (gRT_FrontBuffer.width >> 1)) << 4, (unsigned int)(((float)(2048 - (gRT_FrontBuffer.height >> 1)) + offset_y) * 16.0f), 0, 0);
    SET_QUAD(gs->blend.uv1, u + 1.0f, gRT_BackBuffer.height * 0.001953125f + v + gRT_BackBuffer.height * 0.001953125f / gRT_BackBuffer.height, 0.0f, 0.0f);
    SET_QUAD(gs->blend.pos1, ((gRT_FrontBuffer.width >> 1) + 2048) << 4, (unsigned int)(((float)((gRT_FrontBuffer.height >> 1) + 2048) - offset_y) * 16.0f), 0, 0);

    gs->copy_tag.eop = 1;
    gs->setup_tag.eop = 0;
    gs->frame.fbp = (int)gs->front_base;
    gs->dispfb1.fbp = gs->dispfb2.fbp = gs->front_base;
    gs->offset.ofx = (2048 - (gRT_FrontBuffer.width >> 1)) << 4;
    gs->offset.ofy = (2048 - (gRT_FrontBuffer.height >> 1)) << 4;
    gs->scissor.scax1 = gRT_FrontBuffer.width - 1;
    gs->scissor.scay1 = gRT_FrontBuffer.height - 1;
    *(volatile unsigned long *)0x12000000 = gs->pmode;
    *(volatile unsigned long *)0x120000B0 = gs->bgcolor;
    FlushCache(0);
    UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG(gs);
    customGsSyncPath__FiUs(0, 0);

    gs->frame.fbp = (int)gs->draw_base;
    gs->dispfb1.fbp = gs->dispfb2.fbp = gs->front_base;
    gs->offset.ofx = (2048 - (gRT_BackBuffer.width >> 1)) << 4;
    gs->offset.ofy = (2048 - (gRT_BackBuffer.height >> 1)) << 4;
    gs->scissor.scax1 = gRT_BackBuffer.width - 1;
    gs->scissor.scay1 = gRT_BackBuffer.height - 1;
    gs->setup_tag.eop = 1;
    *(volatile unsigned long *)0x12000000 = gs->pmode;
    *(volatile unsigned long *)0x12000090 = *(unsigned long *)&gs->dispfb2;
    *(volatile unsigned long *)0x120000A0 = gs->display2;
    *(volatile unsigned long *)0x12000070 = *(unsigned long *)&gs->dispfb1;
    *(volatile unsigned long *)0x12000080 = gs->display1;
    *(volatile unsigned long *)0x120000B0 = gs->bgcolor;
    FlushCache(0);
    UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG(gs);
    customGsSyncPath__FiUs(0, 0);

    SET_QUAD(gs->copy.color, 128, 128, 128, 128);
    SET_QUAD(gs->blend.color, 128, 128, 128, 128);

    if (D_01F77934.done == 0) {
        D_01F77934.done = 1;
        D_01F77930 = g_videoFormat;
    }
    if (D_01F7793C.done == 0) {
        D_01F7793C.done = 1;
        D_01F77938 = g_bProgressive;
    }
    if (D_01F77930 != g_videoFormat || D_01F77938 != g_bProgressive) {
        D_01F77930 = g_videoFormat;
        D_01F77938 = g_bProgressive;
        SYSTEM_InitGSSettings__FP12RenderTargetT0bUiT2(&gRT_FrontBuffer, &gRT_BackBuffer, g_bProgressive, g_videoFormat + 2, 0);
    }
}
