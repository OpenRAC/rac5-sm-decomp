/* USA LEVEL_19.REL:0x16A280, retained 192-byte C attempt (2 December 2026); no matching credit.
 * Pinned route: 192 bytes, 15 equal words; the second loop matches. In the
 * first search loop retail keeps separate element and key pointers; this
 * source lets them merge into one induction variable.
 * Reopen with the record layout of the searched list.
 */
typedef struct Target {
    int key;
    char pad_04[0x0C - 0x04];
    int value;
} Target;

typedef struct Rec80 {
    char pad_00[0x46];
    unsigned char flag46;
    char pad_47[0x58 - 0x47];
    Target *target;
    char pad_5C[0x64 - 0x5C];
    int state;
    char pad_68[0x80 - 0x68];
} Rec80;

typedef struct Rec44 {
    char pad_00[0x0C];
    Rec80 *list2;
    char pad_10[0x24 - 0x10];
    int key;
    char pad_28[0x30 - 0x28];
    int count2;
    char pad_34[0x44 - 0x34];
} Rec44;

typedef struct Global {
    char pad_00[0x34];
    Rec44 *list;
    int count;
} Global;

extern Global *D_001B5A20;

int func_16A280(int a0)
{
    Global *g;
    Rec44 *p;
    Rec44 *found;
    Rec80 *p2;
    Rec80 *end;
    char *q;
    int i;
    int n;

    g = D_001B5A20;
    n = g->count;
    found = 0;
    p = g->list;
    q = (char *)p + 0x24;
    for (i = 0; i < n; i++) {
        if (*(int *)q == 0xEEC6E8BF) {
            found = p;
            break;
        }
        p++;
        q += 0x44;
    }
    if (found == 0)
        return 0;
    p2 = found->list2;
    end = p2 + found->count2;
    for (; p2 != end; p2++) {
        if ((p2->state & 7) == 1 && p2->flag46 != 0) {
            if (p2->target->key == a0)
                return p2->target->value;
        }
    }
    return 0;
}
