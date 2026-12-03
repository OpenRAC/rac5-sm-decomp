/* USA boot. Select the resident player WAD for the requested RCPM state.
 * The state offset uses 32-bit wrapping before the unsigned range test.
 * The level index comparison stays signed. The body owns 164 bytes,
 * with one separate alignment word before the next entry. */
extern int D_01EDDAF0;
extern int g_level_index;
extern void HEROSKIN_TermSinglePlayer__Fv(void);
extern int HEROSKIN_InitSinglePlayer__Fv(void);
extern void GLOBALWAD_ReleasePlayerWad__Fv(void);
extern int GLOBALWAD_LoadPlayerWad__F13PlayerWadType(int type);

int MCP_UpdateRCPMLoadState__Fi(int state) {
    if ((unsigned int)state - 0x10u < 5u) {
        if (D_01EDDAF0 == 0) {
            HEROSKIN_TermSinglePlayer__Fv();
            GLOBALWAD_ReleasePlayerWad__Fv();
            GLOBALWAD_LoadPlayerWad__F13PlayerWadType(2);
            D_01EDDAF0 = 1;
        }
        return 1;
    }
    if (D_01EDDAF0 != 0) {
        D_01EDDAF0 = 0;
        GLOBALWAD_ReleasePlayerWad__Fv();
    }
    if (g_level_index > 0) {
        GLOBALWAD_LoadPlayerWad__F13PlayerWadType(1);
        if (HEROSKIN_InitSinglePlayer__Fv() == 0) {
            return 0;
        }
    }
    return 1;
}
