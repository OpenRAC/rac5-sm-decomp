/* RAC5 role
 * Symbol: func_012478
 * Name: ParseLaunchOptions
 * Kind: descriptive
 * Subsystem: Startup / Command line
 * Confidence: high
 * Behavior: Reads a list of option strings. An option starts with a dash and
 *   one or two letters; options with a value take it from the following string
 *   and pass the number to one setting function, or store it through the third
 *   argument. Returns a mask with one bit for each option that was found.
 * Evidence: The letters are c, g, i, l, m, t, v and w, and numbers are
 *   converted with atoi. func_027508, func_027518 and func_027528 each store
 *   one global. The option t compares its value with the strings D_001C1D28
 *   (im) and D_001C1D30 (ctf), so it probably selects a multiplayer game type.
 *   The meaning of the other options is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x012478; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x012478 */
extern void func_0274D8(int);
extern void func_0274C0(int);
extern void func_027528(int);
extern void func_027508(int);
extern void func_027518(int);
extern int atoi(const char *);
extern int strcmp(const char *, const char *);
extern char D_001C1D28[];
extern char D_001C1D30[];

int func_012478(int argc, char **argv, int *out)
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
            func_0274D8(atoi(s));
            mode = 0;
            break;
        case 4:
            flags |= 4;
            func_0274C0(atoi(s));
            mode = 0;
            break;
        case 8:
            flags |= 8;
            func_027528(atoi(s));
            mode = 0;
            break;
        case 0x10:
            flags |= 0x10;
            func_027508(atoi(s));
            mode = 0;
            break;
        case 0x20:
            flags |= 0x20;
            func_027518(atoi(s));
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
            if (strcmp(s, D_001C1D28) == 0) {
                flags |= 0x800;
            } else if (strcmp(s, D_001C1D30) == 0) {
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
