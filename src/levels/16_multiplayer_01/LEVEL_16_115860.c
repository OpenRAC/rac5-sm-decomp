/* LEVEL_16:0x115860 -- updates the hint lines and the focus state of a menu panel when its value changes */
typedef struct Player {
    char pad0[0xF4];
    int slot;
    int padF8;
    int id;
} Player;

typedef struct Panel {
    int id;
    Player *child[4];
    int flags;
    int value;
} Panel;

extern int D_001B8354;
extern int D_001B8358;
extern int D_001B8368;
extern char D_001CF928[];
extern char D_002DF9F0[];

extern unsigned char func_115498(void);
extern Player *func_112CE8(int index);
extern void func_0A7F48(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A7F48((index), (int)(previous), (id)); } while (0)
extern char *func_10F330(int key);
extern char *func_115350(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern void func_115560(int value);
extern void func_115438(int a0, int a1, int a2, int a3);

void func_115860(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_115498() && D_001B8354 < p->value) {
        if (p->id != D_001B8358) {
            for (i = 0; i < 2; i++) {
                pl = func_112CE8(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_001CF928, 0x69E);
                } else {
                    fmt = func_10F330(0x672);
                    sprintf(D_002DF9F0, fmt, func_115350(p->id));
                    func_0A7FD0(pl->slot - 1, D_002DF9F0, 0, 0x5A);
                }
            }
            func_115560(p->id);
        }
        D_001B8354 = p->value;
    }
    if (D_001B8368 && p->value >= D_001B8368) {
        func_115560(p->id);
        func_115438(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}
