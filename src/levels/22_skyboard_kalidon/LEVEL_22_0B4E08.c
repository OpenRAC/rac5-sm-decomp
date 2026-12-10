/* LEVEL_22:0x0B4E08 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_0015FF48;
extern unsigned char D_00160040;
extern int D_0015FF58[];
extern int D_0015FFB8[];
extern SaveMenu D_002815F8;
extern int D_0015FF20;
extern int D_0015FFAC;
extern unsigned char D_0015FF32;
extern unsigned char D_0015FF30;
extern unsigned char D_0015FF50;
extern char D_001707A0[];

extern void func_0A1260(int *state);
extern int func_10CDE0(char *menu, int *list);
extern void func_10CD58(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_10CCB8(SaveMenu *menu, int index);
extern char *func_0949F0(int mode);
extern int func_10B2A8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00160040 = 1;
    if (D_0015FF48 != 0) {
        D_0015FF48 = 0;
        return;
    }

    func_0A1260(D_0015FF58);
    func_10CDE0((char *)&D_002815F8, D_0015FFB8);
    func_10CD58((char *)&D_002815F8);

    if (D_0015FF20 == 1)
        goto mode_write;
    if (D_0015FF20 == 0)
        goto mode_read;
    if (D_0015FF20 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_0015FFAC = 4;
    goto configure;
mode_read3:
    D_0015FFAC = 1;
    goto configure;
mode_read:
    D_0015FFAC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_0015FF32);
    if (D_0015FF30 != 0)
        func_10CCB8(&D_002815F8, 16);
    else if (D_0015FF50 != 0)
        func_10CCB8(&D_002815F8, 13);
    else
        func_10CCB8(&D_002815F8, 29);

    buffer = func_0949F0(0);
    func_10B2A8(0, D_001707A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10B2A8(1, D_001707A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10B2A8(2, D_001707A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10B2A8(3, D_001707A0, buffer);
}
