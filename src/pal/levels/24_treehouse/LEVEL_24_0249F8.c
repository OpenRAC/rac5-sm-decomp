/* RAC5 role
 * Symbol: func_0249F8
 * Name: ResetGlobalState
 * Kind: inferred
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Installs the state block and initializes its fields, including a
 *   zero language value.
 * Evidence: The word at 0x3C is used for movie track selection by
 *   func_0234B8. Other settings remain unidentified.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x024A98
 */

/* LEVEL_24.REL:0x024A98 -- installs and resets the global state block. */
extern unsigned int D_001C4C2C;
extern unsigned char MCP_WideScreenMaster;
extern int func_0249A0(void);
extern int func_024D60(int force);
extern void func_0256F8(void);
extern void func_022188(void);
extern void func_025CF0(void);
extern int func_1BBF50(float v);
extern float SND_GetGlobalMusicVolume__Fv(void);
extern char *strncpy(char *, const char *, unsigned int);
extern void *memset(void *, int, unsigned int);

#define W(off) (*(int *)(D_001C4C2C + (off)))
#define F(off) (*(float *)(D_001C4C2C + (off)))

void func_0249F8(unsigned int g, int arg)
{
    char saved[0x100];

    D_001C4C2C = g;
    *(int *)(g + 0x1C70) = -1;
    if (func_0249A0() && !arg)
        return;
    strncpy(saved, (char *)(D_001C4C2C + 0x60), 0x20);
    memset((void *)D_001C4C2C, 0, 0x13F60);
    strncpy((char *)(D_001C4C2C + 0x60), saved, 0x20);
    func_0256F8();
    func_022188();
    func_024D60(arg);
    *(char *)D_001C4C2C = 1;
    W(0x1C74) = 0;
    W(0x1C6C) = 1;
    W(0x13720) = 0;
    W(0x13728) = 0;
    W(0x1C78) = 0;
    W(0x13F40) = 0;
    W(0x1C70) = -1;
    {
        int v = func_1BBF50(SND_GetGlobalMusicVolume__Fv() * 255.0f);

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
    func_025CF0();
    W(0x20) = MCP_WideScreenMaster;
}
