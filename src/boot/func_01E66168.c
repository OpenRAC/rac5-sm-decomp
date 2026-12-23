/* RAC5 role
 * Symbol: func_01E66168
 * Name: RunTransitionFrame
 * Kind: descriptive
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Runs one frame of the level transition. It animates and draws
 *   the dream, fall, shrink or flight transition, or an empty screen, by the
 *   transition mode. When the level module is loaded it starts it, then waits
 *   until the level is ready and the transition is complete, fades to black
 *   over 30 frames and asks for the next MCP state. Draws the vignette, except
 *   in the flight transition once MCPTRANS_TextTransition__Fv returns 1, and
 *   renders the frame.
 * Evidence: The calls name each transition, such as
 *   MCPTRANS_DREAM_Animate__Ff and MCPTRANS_FALL_Render__Fv.
 *   MCP_StartLevelModule__Fv and MCP_SetState__F10mcpState_t mark the steps
 *   kept in g_substate, and UTIL_DrawFlatShadedRect__FssssUiUi covers 512 by
 *   416 with the rising opacity. The level ready value 2 is written outside
 *   this unit.
 * Scope: SCUS_976.15, BOOT 0x01E66168, one placement
 */

/* USA boot 0x01E66168, 2400 bytes. */
typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    int words[4];
} PacketTag;

typedef struct {
    int pad00;
    int *write;
    PacketTag *tag;
} DisplayList;

typedef struct {
    int pad00;
    int level;
    int previous_level;
    int pad0C[3];
    int level_state;
} McpGlobals;

extern McpGlobals g_McpGlobals;
extern int g_substate;
extern int g_transMode;
extern unsigned char g_TransVignette;
extern struct {
    int frames;
} D_01EDDADC;
extern float g_projMat[];
extern MATRIX4 g_clipMat;
extern DisplayList *display_list_current;
extern PacketTag g_cntTag;

extern void func_01E66D18(void);
extern void func_01E66D50(int update_particles);
extern void func_01E66F78(void);
extern void func_01E66F80(void);
extern void SND_MCPUpdate__FPC7MATRIX4T0(const MATRIX4 *a, const MATRIX4 *b);
extern void CAMERA_PreUpdate__Fv(void);
extern void CAMERA_Update__Fv(void);
extern void CAMERA_CommitToDisplay__Fv(void);
extern void *CAMERA_GetDisplayMatrix__Fv(void);
extern void DRAW_ApplyDisplay__FPC7MATRIX4N20Ui(MATRIX4 *view, float *projection, MATRIX4 *clip, int index);
extern void MCPTRANS_Animate__Ff(float dt);
extern void MCPTRANS_Render__Fv(void);
extern void MCPTRANS_DREAM_Animate__Ff(float dt);
extern void MCPTRANS_DREAM_Render__Fv(void);
extern void MCPTRANS_FALL_Animate__Ff(float dt);
extern void MCPTRANS_FALL_Render__Fv(void);
extern void MCPTRANS_SHRINK_Animate__Ff(float dt);
extern void MCPTRANS_SHRINK_Render__Fv(void);
extern int MCPTRANS_IsComplete__Fv(void);
extern int MCPTRANS_ShouldFade__Fv(void);
extern int MCPTRANS_TextTransition__Fv(void);
extern void MCPTRANS_SetLanding__Fb(char landing);
extern int MCPI_GetGameId__Fv(void);
extern int MCPI_GetLoadProgress__Fv(void);
extern void MCP_StartLevelModule__Fv(void);
extern void MCP_SetState__F10mcpState_t(int state);
extern void PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(int first, int last, unsigned int context, int unused);
extern void DRAW_RenderBegin__FUi(unsigned int context);
extern void DRAW_Render__F10DRAW_LayerT0Ui(int first, int last, unsigned int context);
extern void DRAW_EndUpdate__Fv(void);
extern void DRAW_PostUpdate__FUi(unsigned int context);
extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(DisplayList *list, int a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
extern void SYSTEM_SetDepthTestMode__FbUi(int enable, unsigned int mode);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void RENDEREFFECT_Vignette__FUc(unsigned char opacity);

#define FRAME_STEP (3.0f * (1.0f / 60.0f))

static inline void ApplyCamera(void)
{
    CAMERA_PreUpdate__Fv();
    CAMERA_Update__Fv();
    CAMERA_CommitToDisplay__Fv();
    DRAW_ApplyDisplay__FPC7MATRIX4N20Ui(CAMERA_GetDisplayMatrix__Fv(), g_projMat, &g_clipMat, 0);
}

static inline void RunDream(void)
{
    SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
    MCPTRANS_DREAM_Animate__Ff(FRAME_STEP);
    ApplyCamera();
    MCPTRANS_DREAM_Render__Fv();
}

static inline void RunFall(void)
{
    SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
    MCPTRANS_FALL_Animate__Ff(FRAME_STEP);
    ApplyCamera();
    MCPTRANS_FALL_Render__Fv();
}

static inline void RunShrink(void)
{
    SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
    MCPTRANS_SHRINK_Animate__Ff(FRAME_STEP);
    ApplyCamera();
    MCPTRANS_SHRINK_Render__Fv();
}

static inline void RunFlight(void)
{
    MCPTRANS_Animate__Ff(FRAME_STEP);
    ApplyCamera();
    MCPTRANS_Render__Fv();
}

static inline void RunBlank(void)
{
    ApplyCamera();
    func_01E66F80();
}

static inline void AppendTag(DisplayList *list)
{
    int *word;

    *list->tag = g_cntTag;
    word = list->write;
    word[0] = 0;
    word[1] = 0;
    word[2] = 0;
    word[3] = 0x13000000;
    list->write += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = (PacketTag *)list->write;
    list->write += 4;
}

static inline unsigned char IsFlight(void)
{
    return g_transMode == 2;
}

static inline void DrawVignette(unsigned char needed)
{
    if (needed)
        RENDEREFFECT_Vignette__FUc(g_TransVignette);
}

void func_01E66168(void)
{
    int update_particles = 1;

    D_01EDDADC.frames++;
    func_01E66D18();
    switch (g_substate) {
    case 3:
        break;
    case 4:
        switch (g_transMode) {
        case 0:
            RunDream();
            break;
        case 1:
            break;
        case 4:
            RunFall();
            break;
        case 3:
            RunShrink();
            break;
        case 2:
            SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
            RunFlight();
            break;
        case 5:
            RunBlank();
            break;
        }
        if (MCPI_GetGameId__Fv() != -1) {
            g_substate = 5;
            g_McpGlobals.level = -1;
            g_McpGlobals.level_state = 1;
            MCP_StartLevelModule__Fv();
        }
        break;
    case 5: {
        int complete = 1;

        switch (g_transMode) {
        case 0:
            RunDream();
            break;
        case 1:
            break;
        case 4:
            RunFall();
            break;
        case 3:
            RunShrink();
            break;
        case 2:
            SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
            if ((unsigned int)MCPI_GetLoadProgress__Fv() < 1500000)
                MCPTRANS_SetLanding__Fb(1);
            RunFlight();
            complete = MCPTRANS_IsComplete__Fv();
            break;
        case 5:
            RunBlank();
            break;
        }
        if (g_McpGlobals.level_state == 2 && (complete || MCPTRANS_ShouldFade__Fv())) {
            D_01EDDADC.frames = 0;
            g_substate = 6;
        }
        break;
    }
    case 6: {
        DisplayList *list;

        switch (g_transMode) {
        case 0:
            RunDream();
            break;
        case 1:
            break;
        case 4:
            RunFall();
            break;
        case 3:
            RunShrink();
            break;
        case 2:
            SND_MCPUpdate__FPC7MATRIX4T0(0, 0);
            if ((unsigned int)MCPI_GetLoadProgress__Fv() < 1500000)
                MCPTRANS_SetLanding__Fb(1);
            RunFlight();
            break;
        case 5:
            RunBlank();
            break;
        }
        PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib(0, 29, 0, 0);
        update_particles = 0;
        DRAW_RenderBegin__FUi(0);
        DRAW_Render__F10DRAW_LayerT0Ui(0, 19, 0);
        DRAW_Render__F10DRAW_LayerT0Ui(20, 23, 0);
        DRAW_Render__F10DRAW_LayerT0Ui(24, 31, 0);
        DRAW_EndUpdate__Fv();
        DRAW_PostUpdate__FUi(0);
        list = display_list_current;
        dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(list, 1, 0, 1, 68, (unsigned long)0xFE00 << 23);
        SYSTEM_SetDepthTestMode__FbUi(1, 1);
        UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 512, 416, (D_01EDDADC.frames * 255 / 30) << 24, 0xFFFFFF);
        SYSTEM_SetDepthTestMode__FbUi(1, 2);
        AppendTag(list);
        if (D_01EDDADC.frames == 30)
            MCP_SetState__F10mcpState_t(4);
        break;
    }
    }
    DrawVignette(!IsFlight() || !MCPTRANS_TextTransition__Fv());
    func_01E66F78();
    func_01E66D50(update_particles);
}
