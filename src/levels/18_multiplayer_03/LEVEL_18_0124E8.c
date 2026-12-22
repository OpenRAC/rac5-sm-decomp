/* RAC5 role
 * Symbol: func_0124E8
 * Name: ParseLaunchOptions
 * Kind: descriptive
 * Subsystem: Startup / Command line
 * Confidence: high
 * Behavior: Reads a list of option strings. An option starts with a dash and
 *   one or two letters; options with a value take it from the following string
 *   and pass the number to one setting function, or store it through the third
 *   argument. Returns a mask with one bit for each option that was found.
 * Evidence: The letters are c, g, i, l, m, t, v and w, and numbers are
 *   converted with atoi. func_026F10, func_026F20 and func_026F30 each store
 *   one global. The option t compares its value with the strings D_001C20A8
 *   (im) and D_001C20B0 (ctf), so it probably selects a multiplayer game type.
 *   The meaning of the other options is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0124E8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0124E8 */
extern void func_026EE0(int);
extern void func_026EC8(int);
extern void func_026F30(int);
extern void func_026F10(int);
extern void func_026F20(int);
extern int atoi(const char *);
extern int strcmp(const char *, const char *);
extern char D_001C20A8[];
extern char D_001C20B0[];

int func_0124E8(int argc, char **argv, int *out)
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
            func_026EE0(atoi(s));
            mode = 0;
            break;
        case 4:
            flags |= 4;
            func_026EC8(atoi(s));
            mode = 0;
            break;
        case 8:
            flags |= 8;
            func_026F30(atoi(s));
            mode = 0;
            break;
        case 0x10:
            flags |= 0x10;
            func_026F10(atoi(s));
            mode = 0;
            break;
        case 0x20:
            flags |= 0x20;
            func_026F20(atoi(s));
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
            if (strcmp(s, D_001C20A8) == 0) {
                flags |= 0x800;
            } else if (strcmp(s, D_001C20B0) == 0) {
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
