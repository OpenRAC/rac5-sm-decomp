/*
 * USA FRONTEND.REL:0x0022C0, 660 bytes. A targeted local link reproduced
 * 660/660 body bytes and the 84-byte jump table at 0x106C00 with pinned and
 * the GNU EE assembler at -O2 -G0.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
/* FRONTEND:0x0022C0, 660 bytes. Scans a list of option strings: each dash option sets a flag bit or a pending mode, and the following argument supplies the value. */
extern void func_002CF0(int);
extern void func_002CD8(int);
extern void func_002D40(int);
extern void func_002D20(int);
extern void func_002D30(int);
extern int atoi(const char *);
extern int strcmp(const char *, const char *);
extern char D_00106BE8[];
extern char D_00106BF0[];

int func_0022C0(int argc, char **argv, int *out)
{
    int flags = 0;
    int mode = 0;
    int i;

    for (i = 0; i < argc; i++) {
        char *s = argv[i];

        switch (mode) {
        case 0:
            if (s[0] == '-') {
                switch ((char)(s[1] - 'c')) {
                case 4:
                    mode = 8;
                    break;
                case 6:
                    if (s[2] == 'm') {
                        mode = 4;
                    } else if (s[2] == 'g') {
                        mode = 2;
                    }
                    break;
                case 9:
                    mode = 0x40;
                    break;
                case 10:
                    if (s[2] == 'm') {
                        mode = 0x10;
                    } else if (s[2] == 't') {
                        mode = 0x20;
                    }
                    break;
                case 20:
                    mode = 1;
                    break;
                case 0:
                    flags |= 0x100;
                    break;
                case 19:
                    flags |= 0x200;
                    break;
                case 17:
                    mode = 0x400;
                    break;
                }
            }
            break;
        case 2:
            flags |= 2;
            func_002CF0(atoi(s));
            mode = 0;
            break;
        case 4:
            flags |= 4;
            func_002CD8(atoi(s));
            mode = 0;
            break;
        case 8:
            flags |= 8;
            func_002D40(atoi(s));
            mode = 0;
            break;
        case 0x10:
            flags |= 0x10;
            func_002D20(atoi(s));
            mode = 0;
            break;
        case 0x20:
            flags |= 0x20;
            func_002D30(atoi(s));
            mode = 0;
            break;
        case 0x40:
            if (out) {
                flags |= 0x40;
                *out = atoi(s);
            }
            mode = 0;
            break;
        case 0x400:
            if (strcmp(s, D_00106BE8) == 0) {
                flags |= 0x800;
            } else if (strcmp(s, D_00106BF0) == 0) {
                flags |= 0x1000;
            }
            mode = 0;
            break;
        case 1:
            mode = 0;
            break;
        }
    }
    return flags;
}
