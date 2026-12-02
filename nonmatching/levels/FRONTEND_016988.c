/* FRONTEND.REL:0x016988, pinned / gnu-ee-trial.
 * Linked size is 372 bytes. Retail size is 380 bytes. The first differing word is at +0x6C.
 * Recover the mode dispatch and the argument setup around the named card import.
 */
struct MenuHolder;

extern struct MenuHolder D_00197060;
extern void *D_000304B8[];
extern int D_00030458[];
extern const char D_001080D0[];

extern unsigned char D_00030540;
extern int D_00030428;
extern int D_000304AC;
extern unsigned char D_0003043A;
extern unsigned char D_00030438;
extern unsigned char D_00030454;

extern void func_0209E0(int enabled);
extern void func_020988(void);
extern void func_012100(int *state);
extern int func_022BD0(struct MenuHolder *holder, void **entries);
extern void func_022B48(char *holder);
extern void func_022AA8(struct MenuHolder *holder, int index);
extern char *func_014EB0(int mode);
extern int func_021730(int slot, const char *path, void *buffer);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);

void func_016988(void)
{
    unsigned int buffer;

    D_00030540 = 1;
    func_0209E0(1);
    func_020988();
    func_012100(D_00030458);
    func_022BD0(&D_00197060, D_000304B8);
    func_022B48((char *)&D_00197060);

    {
        int mode = D_00030428;
        if (mode != 1) {
            if (!mode || mode == 3)
                D_000304AC = 1;
        } else {
            D_000304AC = 4;
        }
    }
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_0003043A);

    if (D_00030438) {
        func_022AA8(&D_00197060, 0x10);
    } else if (D_00030454) {
        func_022AA8(&D_00197060, 0x0D);
    } else {
        func_022AA8(&D_00197060, 0x1D);
    }

    buffer = (unsigned int)func_014EB0(0);
    func_021730(0, D_001080D0, (void *)buffer);
    buffer = (buffer + 0x57FF) & ~0x7FFu;
    func_021730(1, D_001080D0, (void *)buffer);
    buffer = (buffer + 0x57FF) & ~0x7FFu;
    func_021730(2, D_001080D0, (void *)buffer);
    buffer = (buffer + 0x57FF) & ~0x7FFu;
    func_021730(3, D_001080D0, (void *)buffer);
}
