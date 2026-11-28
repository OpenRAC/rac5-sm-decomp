/* USA SCUS_976.15 boot: unnamed function at 0x01E65E48, called from main
 * with argc and argv (both unused here).
 * Observed body is 168 bytes, 0x01E65E48..0x01E65EF0, through the return and
 * its delay slot; no alignment word follows, and the next function starts at
 * 0x01E65EF0.
 * Measured 28 November 2026: gnu-ee-trial and the default pinned route, -O2
 * -G0, default GNU assembler, both reproduce all 168 bytes in an isolated
 * object compare with relocations resolved against retail symbols
 * (FULL_EXACT), provided the anonymous constant for the pool configuration
 * resolves to the retail literal at 0x01F1D3A0 (observed value {7, 1}).
 * The function initialises UMD, the MCP message boxes and the Scream sound
 * system, loads the global WAD (returning 0 if that fails), initialises the
 * MCP state system, then the animation system with one cursor pool, draw and
 * particle systems with their memory reservations, and their post-init
 * steps, and returns 1. The name is an address placeholder, not a recovered
 * symbol. No complete-program gate, acceptance or matching credit claimed.
 */
typedef struct ANIM_CursorPoolConfig {
    int size;
    unsigned int count;
} ANIM_CursorPoolConfig;

extern void UMD_Init__Fv(void);
extern void MCPI_CreateMsgBoxes__Fv(void);
extern void SND_InitScream__Fv(void);
extern int GLOBALWAD_Load__Fv(void);
extern void MCP_StateSystemInit__Fv(void);
extern void ANIM_Init__FPC21ANIM_CursorPoolConfigUi(const ANIM_CursorPoolConfig *configs,
                                                    unsigned int count);
extern void DRAW_Init__Fv(void);
extern void DRAW_ReserveMemory__Fiii(int a, int b, int c);
extern void PAR_Init__Fv(void);
extern void PAR_ReserveMemory__Fi(int size);
extern void ANIM_PostInit__Fv(void);
extern void DRAW_PostInit__Fv(void);

int func_1E65E48(int argc, char **argv) {
    UMD_Init__Fv();
    MCPI_CreateMsgBoxes__Fv();
    SND_InitScream__Fv();
    if (GLOBALWAD_Load__Fv() == 0) {
        return 0;
    }
    MCP_StateSystemInit__Fv();
    {
        ANIM_CursorPoolConfig pools[1] = {{7, 1}};

        ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools, 1);
    }
    DRAW_Init__Fv();
    DRAW_ReserveMemory__Fiii(50, 100000, 6000);
    PAR_Init__Fv();
    PAR_ReserveMemory__Fi(25000);
    ANIM_PostInit__Fv();
    DRAW_PostInit__Fv();
    return 1;
}
