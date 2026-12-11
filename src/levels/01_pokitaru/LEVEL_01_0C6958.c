/* LEVEL_01:0x0C6958 -- start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00200BC8;
extern unsigned char D_00200CC0;
extern int D_00200BD8[];
extern int D_00200C38[];
extern SaveMenu D_0032BA38;
extern int D_00200BA0;
extern int D_00200C2C;
extern unsigned char D_00200BB2;
extern unsigned char D_00200BB0;
extern unsigned char D_00200BD0;
extern char D_00213320[];

extern void func_0B2BE0(int *state);
extern int func_135910(char *menu, int *list);
extern void func_135888(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_1357E8(SaveMenu *menu, int index);
extern char *func_0A63E0(int mode);
extern int func_133DD8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00200CC0 = 1;
    if (D_00200BC8 != 0) {
        D_00200BC8 = 0;
        return;
    }

    func_0B2BE0(D_00200BD8);
    func_135910((char *)&D_0032BA38, D_00200C38);
    func_135888((char *)&D_0032BA38);

    if (D_00200BA0 == 1)
        goto mode_write;
    if (D_00200BA0 == 0)
        goto mode_read;
    if (D_00200BA0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00200C2C = 4;
    goto configure;
mode_read3:
    D_00200C2C = 1;
    goto configure;
mode_read:
    D_00200C2C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00200BB2);
    if (D_00200BB0 != 0)
        func_1357E8(&D_0032BA38, 16);
    else if (D_00200BD0 != 0)
        func_1357E8(&D_0032BA38, 13);
    else
        func_1357E8(&D_0032BA38, 29);

    buffer = func_0A63E0(0);
    func_133DD8(0, D_00213320, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_133DD8(1, D_00213320, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_133DD8(2, D_00213320, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_133DD8(3, D_00213320, buffer);
}
