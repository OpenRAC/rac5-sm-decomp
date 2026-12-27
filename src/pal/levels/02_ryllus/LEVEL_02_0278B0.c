/* RAC5 role
 * Symbol: func_0278B0
 * Name: ResetGlobalState
 * Kind: inferred
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Installs the state block and initializes its fields, including a
 *   zero language value.
 * Evidence: The word at 0x3C is used for movie track selection by
 *   func_026098. Other settings remain unidentified.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0279B0
 */

/* LEVEL_02.REL:0x0279B0 -- installs and resets the global state block. */
extern unsigned int D_00208C2C;
extern unsigned char MCP_WideScreenMaster;
extern int func_027858(void);
extern int func_027C18(int force);
extern void func_0285B0(void);
extern void func_024D10(void);
extern void func_028D50(void);
extern int func_1FFF10(float v);
extern float SND_GetGlobalMusicVolume__Fv(void);
extern char *strncpy(char *, const char *, unsigned int);
extern void *memset(void *, int, unsigned int);

#define W(off) (*(int *)(D_00208C2C + (off)))
#define F(off) (*(float *)(D_00208C2C + (off)))

void func_0278B0(unsigned int g, int arg)
{
    char saved[0x100];

    D_00208C2C = g;
    *(int *)(g + 0x1C70) = -1;
    if (func_027858() && !arg)
        return;
    strncpy(saved, (char *)(D_00208C2C + 0x60), 0x20);
    memset((void *)D_00208C2C, 0, 0x13F60);
    strncpy((char *)(D_00208C2C + 0x60), saved, 0x20);
    func_0285B0();
    func_024D10();
    func_027C18(arg);
    *(char *)D_00208C2C = 1;
    W(0x1C74) = 0;
    W(0x1C6C) = 1;
    W(0x13720) = 0;
    W(0x13728) = 0;
    W(0x1C78) = 0;
    W(0x13F40) = 0;
    W(0x1C70) = -1;
    {
        int v = func_1FFF10(SND_GetGlobalMusicVolume__Fv() * 255.0f);

        W(8) = 0;
        W(0xC) = 0;
        W(0x14) = 1;
        W(0x10) = 1;
        W(0x18) = v;
    }
    W(0x1C) = 255;
    W(0x48) = -1;
    W(0x4C) = -1;
    W(0x24) = 0;
    F(0x28) = 1.0f;
    F(0x2C) = -1.0f;
    F(0x30) = 1.0f;
    F(0x34) = 1.0f;
    W(0x38) = 1;
    W(0x44) = 3;
    W(0x50) = 2;
    W(0x3C) = 0;
    W(0x40) = 0;
    func_028D50();
    W(0x20) = MCP_WideScreenMaster;
}
