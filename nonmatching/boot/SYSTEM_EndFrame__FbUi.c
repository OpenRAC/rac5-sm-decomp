/*
 * USA boot interval [0x01E848A8, 0x01E84BBC).
 * The isolated SN link with sdk991111sync emits 768 of 788 body bytes.
 * 140 word positions differ, starting at +0x0.
 * Measure a route that supplies the sync primitive with the retail 8-byte
 * register save slots.
 */

/* Finish the display list, synchronize the GS and set up the next frame. */
typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct RenderTarget {
    int unk0;
    int unk4;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    unsigned char *start;
    unsigned char *cur;
} DLIB_DISPLIST;

typedef struct {
    unsigned char reserved[0x54];
    DLIB_DISPLIST *active;
} DLIB_DISPLIST_DB;

struct GSSettings;

extern RenderTarget gRT_BackBuffer;
extern DLIB_DISPLIST_DB g_displistDb;
extern MATRIX4 g_projection;
extern struct GSSettings D_01F78BE0;
extern unsigned int g_LastDListSize;
extern unsigned int D_01EF57BC;
extern unsigned int clear_color;
extern int cur_MC;
extern unsigned char system_frame_started;

extern void STAT_CPU_DONE__Fv(void);
extern void STAT_GPU_DONE__FUi(unsigned int bytes);
extern void STAT_EndFrame__Fv(void);
extern void STAT_BeginFrame__Fv(void);
extern void MatrixMode(int mode);
extern void LoadMatrix(const MATRIX4 *matrix);
extern void SYSTEM_SetDepthWrite__Fb(unsigned char enable);
extern void SYSTEM_SetDepthTestMode__FbUi(unsigned char enable, unsigned int mode);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(unsigned char enable,
                                           unsigned char reference,
                                           unsigned int mode);
extern void SYSTEM_SetBlendEnabled__Fb(unsigned char enable);
extern void SYSTEM_SetBloomWrite__Fb(unsigned char enable);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(struct GSSettings *settings,
                                                    int frame, int a, int b,
                                                    unsigned char mode,
                                                    unsigned int color);
extern void dlib_displist_set_blend_state(DLIB_DISPLIST *dl, unsigned long state);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    DLIB_DISPLIST *dl, unsigned long mode, unsigned long clamp);
extern void dlib_displist_direct_begin(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_ul64(DLIB_DISPLIST *dl, unsigned long value,
                                      unsigned long register_id);
extern void dlib_displist_direct_end(DLIB_DISPLIST *dl);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DLIB_DISPLIST_DB *db);
extern void UTIL_DrawFlatShadedRect(short x, short y, short width, short height,
                                   unsigned int color, unsigned int depth);
extern void VRAM_RenderFrom(RenderTarget *target, int flag);
extern void VRAM_RenderTo(RenderTarget *target, unsigned int state);
extern void VRAM_SwapFrameBuffers__Fb(unsigned char swap);
extern void TEXMGR_Soil__Fv(void);
extern void FlushCache(int operation);
extern int customGsSyncPath__FiUs(int mode, unsigned short timeout);
extern int DelayThread(int usec);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);

void SYSTEM_EndFrame__FbUi(unsigned char mode, unsigned int color)
{
    RenderTarget *target = &gRT_BackBuffer;
    DLIB_DISPLIST_DB *db = &g_displistDb;
    unsigned int count = 0;
    unsigned int stripe;
    unsigned short height;
    int busy;

    (void)mode;
    STAT_CPU_DONE__Fv();
    STAT_EndFrame__Fv();
    MatrixMode(5);
    LoadMatrix(&g_projection);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    dlib_displist_set_blend_state(db->active, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db->active, 1, 1);
    UTIL_DrawFlatShadedRect(0, 0, 1, target->height, 0xFF000000U, 0);
    UTIL_DrawFlatShadedRect(target->width - 1, 0, 1, target->height, 0xFF000000U, 0);
    UTIL_DrawFlatShadedRect(0, 0, target->width, 1, 0xFF000000U, 0);
    UTIL_DrawFlatShadedRect(0, target->height - 1, target->width, 1, 0xFF000000U, 0);

    height = target->height;
    target->height = 512;
    VRAM_RenderFrom(target, 1);
    target->height = height;
    dlib_displist_direct_begin(db->active);
    dlib_displist_add_data_ul64(db->active, 0, 0x61);
    dlib_displist_direct_end(db->active);

    __builtin_rac5_sync();
    FlushCache(0);
    do {
        busy = customGsSyncPath__FiUs(1, 0);
        ++count;
        DelayThread(80);
        if (count >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = customGsSyncPath__FiUs(0, 0);
        }
    } while (busy);

    STAT_GPU_DONE__FUi(g_LastDListSize);
    VRAM_SwapFrameBuffers__Fb(1);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&D_01F78BE0, (int)D_01EF57BC, 1, 1, 0, color);
    system_frame_started = 0;
    g_LastDListSize = ((db->active->cur - db->active->start) >> 4) * 16;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(db);
    TEXMGR_Soil__Fv();
    cur_MC = -1;
    ++D_01EF57BC;
    STAT_BeginFrame__Fv();
    VRAM_RenderTo(target, 0);

    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 1);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state(db->active, 0x2A);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db->active, 0, 0);
    for (stripe = 0; stripe < 8; ++stripe) {
        UTIL_DrawFlatShadedRect(stripe * 64, 0, 64, 416, clear_color, 0);
    }
}
