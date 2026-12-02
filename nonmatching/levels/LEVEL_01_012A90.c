/* LEVEL_01:0x012A90, 660 bytes. Applies switches and their following arguments. */
extern int atoi(const char *value);
extern int strcmp(const char *value, const char *expected);
extern void func_029EC0(int value);
extern void func_029ED8(int value);
extern void func_029F08(unsigned int value);
extern void func_029F18(unsigned int value);
extern void func_029F28(unsigned int value);
extern const char D_0020BB38[];
extern const char D_0020BB40[];

int func_012A90(int count, char **args, int *output)
{
    int pending = 0;
    int flags = 0;
    int i;

    for (i = 0; i < count; ++i) {
        const char *arg = args[i];

        switch (pending) {
        case 0:
            if (arg[0] != '-')
                break;
            switch ((signed char)arg[1]) {
            case 'g':
                pending = 8;
                break;
            case 'i':
                if (arg[2] == 'm')
                    pending = 4;
                else if (arg[2] == 'g')
                    pending = 2;
                break;
            case 'l':
                pending = 0x40;
                break;
            case 'm':
                if (arg[2] == 'm')
                    pending = 0x10;
                else if (arg[2] == 't')
                    pending = 0x20;
                break;
            case 'w':
                pending = 1;
                break;
            case 'c':
                flags |= 0x100;
                break;
            case 'v':
                flags |= 0x200;
                break;
            case 't':
                pending = 0x400;
                break;
            }
            break;
        case 1:
            pending = 0;
            break;
        case 2:
            flags |= 2;
            func_029ED8(atoi(arg));
            pending = 0;
            break;
        case 4:
            flags |= 4;
            func_029EC0(atoi(arg));
            pending = 0;
            break;
        case 8:
            flags |= 8;
            func_029F28(atoi(arg));
            pending = 0;
            break;
        case 0x10:
            flags |= 0x10;
            func_029F08(atoi(arg));
            pending = 0;
            break;
        case 0x20:
            flags |= 0x20;
            func_029F18(atoi(arg));
            pending = 0;
            break;
        case 0x40:
            if (output) {
                flags |= 0x40;
                *output = atoi(arg);
            }
            pending = 0;
            break;
        case 0x400:
            if (strcmp(arg, D_0020BB38) == 0)
                flags |= 0x800;
            else if (strcmp(arg, D_0020BB40) == 0)
                flags |= 0x1000;
            pending = 0;
            break;
        }
    }
    return flags;
}

/*
 * The pinned GNU EE compiler and SN linker reproduce the 660-byte body and
 * 84-byte table at all 20 USA level placements with reviewed local addresses.
 * The unextended resolver links both sections exactly in LEVEL_01 and first
 * differs at body offset 0xC8 in the other modules with different high halves.
 * With the accepted setter controls applied, only the two string bindings
 * remain. Reopen when the gate can validate the two read-only strings relative
 * to the owned switch table and the affected callers use the parser contract.
 */
