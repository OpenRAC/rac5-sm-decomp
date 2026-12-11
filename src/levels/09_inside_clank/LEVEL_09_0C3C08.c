/* LEVEL_09:0x0C3C08 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001EA9C8;
extern unsigned char D_001EAAC0;
extern int D_001EA9D8[];
extern int D_001EAA38[];
extern SaveMenu D_003131B8;
extern int D_001EA9A0;
extern int D_001EAA2C;
extern unsigned char D_001EA9B2;
extern unsigned char D_001EA9B0;
extern unsigned char D_001EA9D0;
extern char D_001FCF20[];

extern void func_0AFE90(int *state);
extern int func_12E8A8(char *menu, int *list);
extern void func_12E820(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_12E780(SaveMenu *menu, int index);
extern char *func_0A3690(int mode);
extern int func_12CD70(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001EAAC0 = 1;
    if (D_001EA9C8 != 0) {
        D_001EA9C8 = 0;
        return;
    }

    func_0AFE90(D_001EA9D8);
    func_12E8A8((char *)&D_003131B8, D_001EAA38);
    func_12E820((char *)&D_003131B8);

    if (D_001EA9A0 == 1)
        goto mode_write;
    if (D_001EA9A0 == 0)
        goto mode_read;
    if (D_001EA9A0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001EAA2C = 4;
    goto configure;
mode_read3:
    D_001EAA2C = 1;
    goto configure;
mode_read:
    D_001EAA2C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001EA9B2);
    if (D_001EA9B0 != 0)
        func_12E780(&D_003131B8, 16);
    else if (D_001EA9D0 != 0)
        func_12E780(&D_003131B8, 13);
    else
        func_12E780(&D_003131B8, 29);

    buffer = func_0A3690(0);
    func_12CD70(0, D_001FCF20, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12CD70(1, D_001FCF20, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12CD70(2, D_001FCF20, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12CD70(3, D_001FCF20, buffer);
}
