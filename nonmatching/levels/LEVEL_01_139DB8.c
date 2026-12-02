/*
 * USA LEVEL_01.REL, dispatcher at 0x139DB8.
 * The pinned compiler and switch-table link reproduce 156 bytes and the
 * 24-byte table in Pokitaru. In other modules the first unresolved word is
 * at +0x4C after binding the two calls with accepted callee controls.
 * Reopen when the other four local handler roles have accepted C controls.
 */

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x46 - 0x3C];
    unsigned char count;
} RingActor;

typedef struct {
    char pad00[0x38];
    void *w38;
    char pad3C[0xEF - 0x3C];
    unsigned char bEF;
} RingOwner;

/* Match the file-local parameter layouts of the accepted ring handler. */
extern void func_13C480(RingActor *object, RingOwner *state);
extern void func_13C548(char *object, char *state);
extern void func_13C8E8(char *object, char *state);
extern void func_13CCF0(char *object, char *state);
extern void func_139648(char *object, char *state);
extern void func_13C060(char *object);

void func_139DB8(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_13C480((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_13C548(object, state);
        break;
    case 12:
        func_13C8E8(object, state);
        break;
    case 11:
        func_13CCF0(object, state);
        break;
    case 10:
        func_139648(object, state);
        func_13C060(object);
        break;
    case 13:
        break;
    }
}
