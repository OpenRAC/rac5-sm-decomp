/* LEVEL_04:0x0CC170 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_0021A088;
extern unsigned char D_0021A180;
extern int D_0021A098[];
extern int D_0021A0F8[];
extern SaveMenu D_00346238;
extern int D_0021A060;
extern int D_0021A0EC;
extern unsigned char D_0021A072;
extern unsigned char D_0021A070;
extern unsigned char D_0021A090;
extern char D_0022CCA0[];

extern void func_0B8190(int *state);
extern int func_141D90(char *menu, int *list);
extern void func_141D08(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_141C68(SaveMenu *menu, int index);
extern char *func_0AB5F0(int mode);
extern int func_140258(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_0021A180 = 1;
    if (D_0021A088 != 0) {
        D_0021A088 = 0;
        return;
    }

    func_0B8190(D_0021A098);
    func_141D90((char *)&D_00346238, D_0021A0F8);
    func_141D08((char *)&D_00346238);

    if (D_0021A060 == 1)
        goto mode_write;
    if (D_0021A060 == 0)
        goto mode_read;
    if (D_0021A060 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_0021A0EC = 4;
    goto configure;
mode_read3:
    D_0021A0EC = 1;
    goto configure;
mode_read:
    D_0021A0EC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_0021A072);
    if (D_0021A070 != 0)
        func_141C68(&D_00346238, 16);
    else if (D_0021A090 != 0)
        func_141C68(&D_00346238, 13);
    else
        func_141C68(&D_00346238, 29);

    buffer = func_0AB5F0(0);
    func_140258(0, D_0022CCA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_140258(1, D_0022CCA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_140258(2, D_0022CCA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_140258(3, D_0022CCA0, buffer);
}
