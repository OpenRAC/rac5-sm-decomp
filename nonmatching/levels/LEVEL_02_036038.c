/* USA LEVEL_02.REL 0x036038, 340-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 284 bytes, 81 differing words, first at +0x4.
 * The prologue and search loop schedule differ. The other modules also
 * need translated array, global and helper addresses.
 * To reopen, recover the embedded lookup form and precise forwarded
 * parameter type, then measure the three sets of bindings.
 */

struct Entry {
    char pad[0x24];
    unsigned int type;
    char gap[0x1c];
};

struct Entries {
    char pad[0x34];
    struct Entry *records;
    unsigned int count;
};

extern struct Entries *D_0021BD50;
extern int D_00222A88[2];
extern char D_0022CD40[];
extern char *func_082E40(struct Entry *record, int type, char *data, int flags);
extern void func_1611C0(char *object, int first, int second, unsigned char state);

void func_036038(char *object, int second, unsigned char state)
{
    char **children = (char **)(*(char **)(object + 0x58) + 4);
    unsigned int i;

    for (i = 0; i < 2; i++) {
        int type = D_00222A88[i];
        struct Entry *record = D_0021BD50->records;
        unsigned int count = D_0021BD50->count;
        char *child = 0;
        unsigned int index;

        for (index = 0; index < count; index++, record++) {
            if (record->type == 0xc3237b9bu) {
                child = func_082E40(record, type, D_0022CD40, 0xff);
                break;
            }
        }

        children[i] = child;
        if (child != 0) {
            *(unsigned int *)(child + 0x64) |= 0x20;
            func_1611C0(children[i], (int)object, second, state);
        }
    }
}
