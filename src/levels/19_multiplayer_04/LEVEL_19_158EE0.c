/* LEVEL_19:0x158EE0 -- sets the object's mode byte; leaving mode 0 clears the effect counter, entering mode 4 stops the running effect and announces the target. */
extern char D_002E5758[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void *func_113490(int index);
extern void func_06F9A8(int h);
extern char *func_10F9D0(int id);
extern char *func_115AC8(int t);
extern void func_0A78A8(int slot, char *text, int a, int b);
extern void func_115CD8(int t);
extern void func_115BB0(int a, int b, int c, int d);

void func_158EE0(char *o, unsigned char st)
{
    char *ply;
    char *ctl;

    ctl = *(char **)(o + 0x58);
    ply = func_113490(*(int *)(*(char **)(o + 0x54) + 0x10));
    switch (st) {
    case 0:
        *(int *)(ctl + 4) = 0;
        break;
    case 4:
        if (*(int *)ctl != 0) {
            ((void (*)(int h, int f))func_06F9A8)(*(int *)ctl, 1);
            *(int *)ctl = 0;
        }
        if (*(int *)(ctl + 8) == *(int *)(ply + 0xFC)) {
            sprintf(D_002E5758, func_10F9D0(0x28B), func_115AC8(*(int *)(ctl + 8)));
            func_0A78A8(*(int *)(ply + 0xF4) - 1, D_002E5758, 0, 0x5A);
        } else {
            sprintf(D_002E5758, func_10F9D0(0x28C), func_115AC8(*(int *)(ctl + 8)));
            func_0A78A8(*(int *)(ply + 0xF4) - 1, D_002E5758, 0, 0x5A);
        }
        func_115CD8(*(int *)(ctl + 8));
        func_115BB0(1, 0, 0x5A, 0);
        break;
    }
    *(unsigned char *)(o + 0x45) = st;
}
