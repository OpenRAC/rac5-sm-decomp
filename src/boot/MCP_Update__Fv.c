/* RAC5 role
 * Symbol: MCP_Update__Fv
 * Name: MCP_Update
 * Kind: recovered
 * Subsystem: Boot / Main program
 * Confidence: high
 * Behavior: Runs one step of the module program: handles the waiting
 *   messages, then runs the idle, the loading or the playing state, or waits
 *   80 milliseconds in state 4, and finishes the step.
 * Evidence: The boot symbol table names this address. MCP_GetState__Fv gives
 *   the state and MCP_UpdatePost__Fv ends the step. func_01E66168 runs the
 *   level transition of the playing state.
 * Scope: SCUS_976.15, BOOT 0x01E66060, one placement
 */

/* USA boot 0x01E66060, 168 bytes. */
extern void MCPI_HandleMessages__Fb(int on);
extern int MCP_GetState__Fv(void);
extern void MCP_StateIdle__Fv(void);
extern void MCP_StateLoading__Fv(void);
extern void func_01E66168(void);
extern void MCP_UpdatePost__Fv(void);
extern void DelayThread(unsigned int usec);

void MCP_Update__Fv(void) {
    MCPI_HandleMessages__Fb(0);
    switch (MCP_GetState__Fv()) {
    case 1:
        MCP_StateIdle__Fv();
        break;
    case 2:
        MCP_StateLoading__Fv();
        break;
    case 3:
        func_01E66168();
        break;
    case 4:
        DelayThread(0x13880);
        break;
    }
    MCP_UpdatePost__Fv();
}
