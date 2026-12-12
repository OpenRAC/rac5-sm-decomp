/* USA boot 0x01E66D50, 548 bytes.
 * Measured 12 December 2026: all 548 body bytes are exact on the pinned
 * compiler with the GNU assembler, but only when g_FadeLevel is read as an
 * array element, which keeps a display-list load after its store. As a
 * scalar the body is 128 of 137 words. Accepted func_01E66B28 declares the
 * same address as a scalar int, so this form is retained, not proposed.
 * The packet words are cleared in ascending order.
 * Reopen when the type of the object at 0x01EDDAD4 is established.
 */
/* USA boot: finish rendering and apply the full-screen fade packet. */
typedef struct { unsigned int words[4]; } GifTag;
typedef struct {
    unsigned int reserved;
    GifTag *next;
    GifTag *last;
} DisplayList;

extern unsigned char D_01EDDAAC;
extern unsigned int g_FadeLevel[];
extern unsigned int g_FadeInRate;
extern unsigned int g_MCP_FrameSwapColor, g_mcpFrameCount;
extern DisplayList *display_list_current;
extern GifTag g_cntTag;

extern void PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(int, int, unsigned int, int);
extern void DRAW_RenderBegin__FUi(unsigned int);
extern void DRAW_Render__F10DRAW_LayerT0Ui(int, int, unsigned int);
extern void DRAW_EndUpdate__Fv(void);
extern void DRAW_PostUpdate__FUi(unsigned int);
extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
    void *, int, unsigned long, unsigned long, unsigned long, unsigned long);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(int, int, int, int,
                                              unsigned int, unsigned int);
extern void SYSTEM_EndFrame__FbUi(unsigned char, unsigned int);

static __inline__ void append_fade_tag(DisplayList *list)
{
    GifTag *tag;

    *list->last = g_cntTag;
    tag = list->next;
    tag->words[0] = 0;
    tag->words[1] = 0;
    tag->words[2] = 0;
    tag->words[3] = 0x13000000;
    ++list->next;
    *(unsigned short *)list->last = 1;
    list->last = list->next;
    ++list->next;
}

void func_01E66D50(int update_particles)
{
    DisplayList *list;

    if (D_01EDDAAC == 0)
        return;
    if (update_particles)
        PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(0, 29, 0, 0);
    DRAW_RenderBegin__FUi(0);
    DRAW_Render__F10DRAW_LayerT0Ui(0, 19, 0);
    DRAW_Render__F10DRAW_LayerT0Ui(20, 23, 0);
    DRAW_Render__F10DRAW_LayerT0Ui(24, 31, 0);
    DRAW_EndUpdate__Fv();
    DRAW_PostUpdate__FUi(0);

    if (g_FadeLevel[0] < 255U) {
        list = display_list_current;
        dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
            list, 1, 0, 1, 68, (unsigned long)0xfe00 << 23);
        append_fade_tag(list);
        SYSTEM_SetDepthTestMode__FbUi(1, 1);
        UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 512, 416,
                                           (255U - g_FadeLevel[0]) << 24, 0xffffffU);
        SYSTEM_SetDepthTestMode__FbUi(1, 2);
        g_FadeLevel[0] += g_FadeInRate;
        append_fade_tag(list);
    }
    SYSTEM_EndFrame__FbUi(1, g_MCP_FrameSwapColor);
    ++g_mcpFrameCount;
}
