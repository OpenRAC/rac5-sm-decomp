/* LEVEL_08:0x0D1880 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00249A88;
extern unsigned char D_00249B80;
extern int D_00249A98[];
extern int D_00249AF8[];
extern SaveMenu D_0037ACB8;
extern int D_00249A60;
extern int D_00249AEC;
extern unsigned char D_00249A72;
extern unsigned char D_00249A70;
extern unsigned char D_00249A90;
extern char D_0025CFA0[];

extern void func_0BD878(int *state);
extern int func_146E48(char *menu, int *list);
extern void func_146DC0(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_146D20(SaveMenu *menu, int index);
extern char *func_0B0CD8(int mode);
extern int func_145310(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00249B80 = 1;
    if (D_00249A88 != 0) {
        D_00249A88 = 0;
        return;
    }

    func_0BD878(D_00249A98);
    func_146E48((char *)&D_0037ACB8, D_00249AF8);
    func_146DC0((char *)&D_0037ACB8);

    if (D_00249A60 == 1)
        goto mode_write;
    if (D_00249A60 == 0)
        goto mode_read;
    if (D_00249A60 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00249AEC = 4;
    goto configure;
mode_read3:
    D_00249AEC = 1;
    goto configure;
mode_read:
    D_00249AEC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00249A72);
    if (D_00249A70 != 0)
        func_146D20(&D_0037ACB8, 16);
    else if (D_00249A90 != 0)
        func_146D20(&D_0037ACB8, 13);
    else
        func_146D20(&D_0037ACB8, 29);

    buffer = func_0B0CD8(0);
    func_145310(0, D_0025CFA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_145310(1, D_0025CFA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_145310(2, D_0025CFA0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_145310(3, D_0025CFA0, buffer);
}
