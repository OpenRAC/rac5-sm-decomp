/* LEVEL_21:0x0A6FA0 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00155848;
extern unsigned char D_00155940;
extern int D_00155858[];
extern int D_001558B8[];
extern SaveMenu D_00243278;
extern int D_00155820;
extern int D_001558AC;
extern unsigned char D_00155832;
extern unsigned char D_00155830;
extern unsigned char D_00155850;
extern char D_00167AA0[];

extern void func_0934A8(int *state);
extern int func_0F47D8(char *menu, int *list);
extern void func_0F4750(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_0F46B0(SaveMenu *menu, int index);
extern char *func_086CA8(int mode);
extern int func_0F2CA0(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00155940 = 1;
    if (D_00155848 != 0) {
        D_00155848 = 0;
        return;
    }

    func_0934A8(D_00155858);
    func_0F47D8((char *)&D_00243278, D_001558B8);
    func_0F4750((char *)&D_00243278);

    if (D_00155820 == 1)
        goto mode_write;
    if (D_00155820 == 0)
        goto mode_read;
    if (D_00155820 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001558AC = 4;
    goto configure;
mode_read3:
    D_001558AC = 1;
    goto configure;
mode_read:
    D_001558AC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00155832);
    if (D_00155830 != 0)
        func_0F46B0(&D_00243278, 16);
    else if (D_00155850 != 0)
        func_0F46B0(&D_00243278, 13);
    else
        func_0F46B0(&D_00243278, 29);

    buffer = func_086CA8(0);
    func_0F2CA0(0, D_00167AA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0F2CA0(1, D_00167AA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0F2CA0(2, D_00167AA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0F2CA0(3, D_00167AA0, buffer);
}
