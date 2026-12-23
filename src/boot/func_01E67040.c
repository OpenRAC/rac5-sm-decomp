/* RAC5 role
 * Symbol: func_01E67040
 * Name: StartLevelTransition
 * Kind: descriptive
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Starts the transition to the current level. Without a level it
 *   only selects a waiting state and ends the main loop. Otherwise it prepares
 *   textures, fonts, lights, materials, camera, particles and all transitions,
 *   starts loading the level module, and picks the transition mode and the
 *   background color from the level, the previous level and whether the level
 *   was seen before.
 * Evidence: g_transMode and g_MCP_FrameSwapColor receive the choice;
 *   MCP_LoadLevelModule__Fi and MCP_HasLevelBeenSeen__FUi receive the level.
 *   The flag D_01EDDAC8 makes the effects load only the first time. A level
 *   value of -2 clears g_MainThreadOn.
 * Scope: SCUS_976.15, BOOT 0x01E67040, one placement
 */

/* USA boot 0x01E67040, 584 bytes. */
typedef struct {
    int pad00;
    int level;
    int previous_level;
} McpGlobals;

extern McpGlobals g_McpGlobals;
extern int g_substate;
extern int g_transMode;
extern unsigned int g_MCP_FrameSwapColor;
extern unsigned char g_MainThreadOn;
extern int D_01EDDAC8;

extern void SND_ClearListenerData__Fv(void);
extern void TEXMGR_Initialize__Fv(void);
extern void TEXMGR_Soil__Fv(void);
extern void MCP_InitMaxCharDrop__Fv(void);
extern void LIGHT_Init__Fv(void);
extern void MATERIAL_Init__Fv(void);
extern void CAMERA_Init__Fv(void);
extern void *MCP_UpdateCameraCB__FPfT014CameraSystemIDPv(float *dt, float *view, int id, void *ctx);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *update, void *context);
extern void PART_Init__Fv(void);
extern void func_01E66C50(int init_graphics);
extern void MCPTRANS_SetLevel__F16LEVEL_IDENTIFIER(int level);
extern void MCPTRANS_SetPrevLevel__F16LEVEL_IDENTIFIER(int level);
extern int MCPTRANS_GetLevel__Fv(void);
extern void MCPTRANS_SHRINK_Init__Fb(int create);
extern void MCPTRANS_FALL_Init__Fb(int create);
extern void MCPTRANS_DREAM_Init__Fb(int create);
extern void MCPTRANS_Init__Fb(int load_effects);
extern void PAR_PostInit__Fv(void);
extern void MCPI_ResetLoadProgress__Fv(void);
extern int MCP_LoadLevelModule__Fi(int level);
extern int MCP_HasLevelBeenSeen__FUi(unsigned int level);

void func_01E67040(void)
{
    int seen;

    SND_ClearListenerData__Fv();
    if (g_McpGlobals.level == -2) {
        g_substate = 3;
        g_MainThreadOn = 0;
        return;
    }
    if (D_01EDDAC8)
        TEXMGR_Initialize__Fv();
    TEXMGR_Soil__Fv();
    MCP_InitMaxCharDrop__Fv();
    LIGHT_Init__Fv();
    MATERIAL_Init__Fv();
    CAMERA_Init__Fv();
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, MCP_UpdateCameraCB__FPfT014CameraSystemIDPv, 0);
    PART_Init__Fv();
    func_01E66C50(0);
    MCPTRANS_SetLevel__F16LEVEL_IDENTIFIER(g_McpGlobals.level);
    MCPTRANS_SetPrevLevel__F16LEVEL_IDENTIFIER(g_McpGlobals.previous_level);
    MCPTRANS_SHRINK_Init__Fb(D_01EDDAC8 != 0);
    MCPTRANS_FALL_Init__Fb(D_01EDDAC8 != 0);
    MCPTRANS_DREAM_Init__Fb(D_01EDDAC8 != 0);
    MCPTRANS_Init__Fb(D_01EDDAC8 != 0);
    if (D_01EDDAC8)
        PAR_PostInit__Fv();
    MCPI_ResetLoadProgress__Fv();
    MCP_LoadLevelModule__Fi(g_McpGlobals.level);
    seen = MCP_HasLevelBeenSeen__FUi(MCPTRANS_GetLevel__Fv());
    switch (MCPTRANS_GetLevel__Fv()) {
    case -1:
    case 0:
        g_transMode = 5;
        g_MCP_FrameSwapColor = 0xFFFFFFFF;
        break;
    case 9:
        g_transMode = 3;
        g_MCP_FrameSwapColor = 0xFFFFFFFF;
        break;
    case 5:
    case 6:
        if (seen) {
            g_MCP_FrameSwapColor = 0x40FFFFFF;
            g_transMode = 0;
        } else {
            g_transMode = 2;
            g_MCP_FrameSwapColor = 0x80FFFFFF;
        }
        break;
    case 8:
        g_MCP_FrameSwapColor = 0xFFFFFFFF;
        if (g_McpGlobals.previous_level == 9) {
            g_transMode = 4;
        } else {
            g_transMode = 2;
            g_MCP_FrameSwapColor = 0x80FFFFFF;
        }
        break;
    case 4:
        if (g_McpGlobals.previous_level == 3 && !seen) {
            g_MCP_FrameSwapColor = 0x40FFFFFF;
            g_transMode = 0;
        } else {
            g_transMode = 2;
            g_MCP_FrameSwapColor = 0x80FFFFFF;
        }
        break;
    default:
        g_transMode = 2;
        g_MCP_FrameSwapColor = 0x80FFFFFF;
        break;
    }
    g_substate = 4;
    D_01EDDAC8 = 0;
}
