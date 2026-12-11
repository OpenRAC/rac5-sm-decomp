/* LEVEL_17:0x0B4B08 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001A2240;
extern unsigned char D_001A2338;
extern int D_001A2250[];
extern int D_001A22B0[];
extern SaveMenu D_0026AC78;
extern int D_001A2218;
extern int D_001A22A4;
extern unsigned char D_001A222A;
extern unsigned char D_001A2228;
extern unsigned char D_001A2248;
extern char D_001BB4E0[];

extern void func_0A0A40(int *state);
extern int func_111558(char *menu, int *list);
extern void func_1114D0(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_111430(SaveMenu *menu, int index);
extern char *func_094BB8(int mode);
extern int func_1100C0(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001A2338 = 1;
    if (D_001A2240 != 0) {
        D_001A2240 = 0;
        return;
    }

    func_0A0A40(D_001A2250);
    func_111558((char *)&D_0026AC78, D_001A22B0);
    func_1114D0((char *)&D_0026AC78);

    if (D_001A2218 == 1)
        goto mode_write;
    if (D_001A2218 == 0)
        goto mode_read;
    if (D_001A2218 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001A22A4 = 4;
    goto configure;
mode_read3:
    D_001A22A4 = 1;
    goto configure;
mode_read:
    D_001A22A4 = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001A222A);
    if (D_001A2228 != 0)
        func_111430(&D_0026AC78, 16);
    else if (D_001A2248 != 0)
        func_111430(&D_0026AC78, 13);
    else
        func_111430(&D_0026AC78, 29);

    buffer = func_094BB8(0);
    func_1100C0(0, D_001BB4E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1100C0(1, D_001BB4E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1100C0(2, D_001BB4E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1100C0(3, D_001BB4E0, buffer);
}
