/* LEVEL_10:0x0C7CD0 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00209BC8;
extern unsigned char D_00209CC0;
extern int D_00209BD8[];
extern int D_00209C38[];
extern SaveMenu D_00334E38;
extern int D_00209BA0;
extern int D_00209C2C;
extern unsigned char D_00209BB2;
extern unsigned char D_00209BB0;
extern unsigned char D_00209BD0;
extern char D_0021C2A0[];

extern void func_0B3DB8(int *state);
extern int func_133790(char *menu, int *list);
extern void func_133708(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_133668(SaveMenu *menu, int index);
extern char *func_0A74F8(int mode);
extern int func_131C58(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00209CC0 = 1;
    if (D_00209BC8 != 0) {
        D_00209BC8 = 0;
        return;
    }

    func_0B3DB8(D_00209BD8);
    func_133790((char *)&D_00334E38, D_00209C38);
    func_133708((char *)&D_00334E38);

    if (D_00209BA0 == 1)
        goto mode_write;
    if (D_00209BA0 == 0)
        goto mode_read;
    if (D_00209BA0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00209C2C = 4;
    goto configure;
mode_read3:
    D_00209C2C = 1;
    goto configure;
mode_read:
    D_00209C2C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00209BB2);
    if (D_00209BB0 != 0)
        func_133668(&D_00334E38, 16);
    else if (D_00209BD0 != 0)
        func_133668(&D_00334E38, 13);
    else
        func_133668(&D_00334E38, 29);

    buffer = func_0A74F8(0);
    func_131C58(0, D_0021C2A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_131C58(1, D_0021C2A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_131C58(2, D_0021C2A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_131C58(3, D_0021C2A0, buffer);
}
