/* RAC5 role
 * Symbol: func_01E66D50
 * Name: RenderFrameWithFade
 * Kind: descriptive
 * Subsystem: Memory card screen / Rendering
 * Confidence: high
 * Behavior: Renders one frame when rendering is enabled: optionally updates the
 *   particles, draws all layers and finishes the draw lists. While the fade
 *   level is below 255, draws a full-screen black rectangle with the remaining
 *   opacity and raises the level. Then ends the frame and counts it.
 * Evidence: g_FadeLevel and g_FadeInRate are boot symbols. The three
 *   DRAW_Render__F10DRAW_LayerT0Ui calls cover layers 0 to 31, and
 *   UTIL_DrawFlatShadedRect__FssssUiUi covers 512 by 416.
 * Scope: SCUS_976.15, BOOT 0x01E66D50, one placement
 */

/* USA boot 0x01E66D50, 548 bytes. The display list is addressed through byte
 * offsets, as in the accepted src/boot/SYSTEM_SetBloomWrite__Fb.c. The fade
 * level is the scalar int that src/boot/func_01E66B28.c stores.
 */
typedef struct { unsigned int words[4]; } GifTag;

extern unsigned char D_01EDDAAC;
extern int g_FadeLevel;
extern unsigned int g_FadeInRate;
extern unsigned int g_MCP_FrameSwapColor, g_mcpFrameCount;
extern char *display_list_current;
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

static __inline__ void append_fade_tag(char *list)
{
    unsigned int *tag;

    **(GifTag **)(list + 8) = g_cntTag;
    tag = *(unsigned int **)(list + 4);
    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0x13000000;
    *(char **)(list + 4) += 0x10;
    **(unsigned short **)(list + 8) = 1;
    *(char **)(list + 8) = *(char **)(list + 4);
    *(char **)(list + 4) += 0x10;
}

void func_01E66D50(int update_particles)
{
    char *list;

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

    if ((unsigned int)g_FadeLevel < 255U) {
        list = display_list_current;
        dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
            list, 1, 0, 1, 68, (unsigned long)0xfe00 << 23);
        append_fade_tag(list);
        SYSTEM_SetDepthTestMode__FbUi(1, 1);
        UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 512, 416,
                                           (255U - (unsigned int)g_FadeLevel) << 24, 0xffffffU);
        SYSTEM_SetDepthTestMode__FbUi(1, 2);
        g_FadeLevel += g_FadeInRate;
        append_fade_tag(list);
    }
    SYSTEM_EndFrame__FbUi(1, g_MCP_FrameSwapColor);
    ++g_mcpFrameCount;
}
