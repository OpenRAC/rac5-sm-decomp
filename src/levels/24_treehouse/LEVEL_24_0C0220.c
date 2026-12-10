/* LEVEL_24:0x0C0220 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001D1848;
extern unsigned char D_001D1940;
extern int D_001D1858[];
extern int D_001D18B8[];
extern SaveMenu D_002F78F8;
extern int D_001D1820;
extern int D_001D18AC;
extern unsigned char D_001D1832;
extern unsigned char D_001D1830;
extern unsigned char D_001D1850;
extern char D_001E40A0[];

extern void func_0AC458(int *state);
extern int func_12B410(char *menu, int *list);
extern void func_12B388(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_12B2E8(SaveMenu *menu, int index);
extern char *func_09FC58(int mode);
extern int func_1298D8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001D1940 = 1;
    if (D_001D1848 != 0) {
        D_001D1848 = 0;
        return;
    }

    func_0AC458(D_001D1858);
    func_12B410((char *)&D_002F78F8, D_001D18B8);
    func_12B388((char *)&D_002F78F8);

    if (D_001D1820 == 1)
        goto mode_write;
    if (D_001D1820 == 0)
        goto mode_read;
    if (D_001D1820 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001D18AC = 4;
    goto configure;
mode_read3:
    D_001D18AC = 1;
    goto configure;
mode_read:
    D_001D18AC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001D1832);
    if (D_001D1830 != 0)
        func_12B2E8(&D_002F78F8, 16);
    else if (D_001D1850 != 0)
        func_12B2E8(&D_002F78F8, 13);
    else
        func_12B2E8(&D_002F78F8, 29);

    buffer = func_09FC58(0);
    func_1298D8(0, D_001E40A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1298D8(1, D_001E40A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1298D8(2, D_001E40A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1298D8(3, D_001E40A0, buffer);
}
