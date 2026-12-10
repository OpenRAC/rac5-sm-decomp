/* LEVEL_23:0x0BD6F8 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001D3FC8;
extern unsigned char D_001D40C0;
extern int D_001D3FD8[];
extern int D_001D4038[];
extern SaveMenu D_002FCE78;
extern int D_001D3FA0;
extern int D_001D402C;
extern unsigned char D_001D3FB2;
extern unsigned char D_001D3FB0;
extern unsigned char D_001D3FD0;
extern char D_001E64A0[];

extern void func_0A99C0(int *state);
extern int func_127088(char *menu, int *list);
extern void func_127000(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_126F60(SaveMenu *menu, int index);
extern char *func_09D150(int mode);
extern int func_125550(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001D40C0 = 1;
    if (D_001D3FC8 != 0) {
        D_001D3FC8 = 0;
        return;
    }

    func_0A99C0(D_001D3FD8);
    func_127088((char *)&D_002FCE78, D_001D4038);
    func_127000((char *)&D_002FCE78);

    if (D_001D3FA0 == 1)
        goto mode_write;
    if (D_001D3FA0 == 0)
        goto mode_read;
    if (D_001D3FA0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001D402C = 4;
    goto configure;
mode_read3:
    D_001D402C = 1;
    goto configure;
mode_read:
    D_001D402C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001D3FB2);
    if (D_001D3FB0 != 0)
        func_126F60(&D_002FCE78, 16);
    else if (D_001D3FD0 != 0)
        func_126F60(&D_002FCE78, 13);
    else
        func_126F60(&D_002FCE78, 29);

    buffer = func_09D150(0);
    func_125550(0, D_001E64A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_125550(1, D_001E64A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_125550(2, D_001E64A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_125550(3, D_001E64A0, buffer);
}
