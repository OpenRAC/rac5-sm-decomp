/* RAC5 role
 * Symbol: func_012AB0
 * Name: ParseLaunchOptions
 * Kind: descriptive
 * Subsystem: Startup / Command line
 * Confidence: high
 * Behavior: Reads a list of option strings. An option starts with a dash and
 *   one or two letters; options with a value take it from the following string
 *   and pass the number to one setting function, or store it through the third
 *   argument. Returns a mask with one bit for each option that was found.
 * Evidence: The letters are c, g, i, l, m, t, v and w, and numbers are
 *   converted with atoi. func_029D00, func_029D10 and func_029D20 each store
 *   one global. The option t compares its value with the strings D_00224A38
 *   (im) and D_00224A40 (ctf), so it probably selects a multiplayer game type.
 *   The meaning of the other options is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x012AB0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x012AB0 */
extern void func_029CD0(int);
extern void func_029CB8(int);
extern void func_029D20(int);
extern void func_029D00(int);
extern void func_029D10(int);
extern int atoi(const char *);
extern int strcmp(const char *, const char *);
extern char D_00224A38[];
extern char D_00224A40[];

int func_012AB0(int argc, char **argv, int *out)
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
            func_029CD0(atoi(s));
            mode = 0;
            break;
        case 4:
            flags |= 4;
            func_029CB8(atoi(s));
            mode = 0;
            break;
        case 8:
            flags |= 8;
            func_029D20(atoi(s));
            mode = 0;
            break;
        case 0x10:
            flags |= 0x10;
            func_029D00(atoi(s));
            mode = 0;
            break;
        case 0x20:
            flags |= 0x20;
            func_029D10(atoi(s));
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
            if (strcmp(s, D_00224A38) == 0) {
                flags |= 0x800;
            } else if (strcmp(s, D_00224A40) == 0) {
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
