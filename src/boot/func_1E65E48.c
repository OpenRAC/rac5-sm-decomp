/* Initialize game services and the cursor pool. Failure to load the global
 * WAD stops startup before state, animation, drawing and particles initialize. */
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
