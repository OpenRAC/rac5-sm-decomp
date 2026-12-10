/* LEVEL_16:0x0B55C8 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001AEC40;
extern unsigned char D_001AED38;
extern int D_001AEC50[];
extern int D_001AECB0[];
extern SaveMenu D_00279978;
extern int D_001AEC18;
extern int D_001AECA4;
extern unsigned char D_001AEC2A;
extern unsigned char D_001AEC28;
extern unsigned char D_001AEC48;
extern char D_001C8060[];

extern void func_0A1548(int *state);
extern int func_111FE0(char *menu, int *list);
extern void func_111F58(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_111EB8(SaveMenu *menu, int index);
extern char *func_0956C0(int mode);
extern int func_110B48(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001AED38 = 1;
    if (D_001AEC40 != 0) {
        D_001AEC40 = 0;
        return;
    }

    func_0A1548(D_001AEC50);
    func_111FE0((char *)&D_00279978, D_001AECB0);
    func_111F58((char *)&D_00279978);

    if (D_001AEC18 == 1)
        goto mode_write;
    if (D_001AEC18 == 0)
        goto mode_read;
    if (D_001AEC18 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001AECA4 = 4;
    goto configure;
mode_read3:
    D_001AECA4 = 1;
    goto configure;
mode_read:
    D_001AECA4 = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001AEC2A);
    if (D_001AEC28 != 0)
        func_111EB8(&D_00279978, 16);
    else if (D_001AEC48 != 0)
        func_111EB8(&D_00279978, 13);
    else
        func_111EB8(&D_00279978, 29);

    buffer = func_0956C0(0);
    func_110B48(0, D_001C8060, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_110B48(1, D_001C8060, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_110B48(2, D_001C8060, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_110B48(3, D_001C8060, buffer);
}
