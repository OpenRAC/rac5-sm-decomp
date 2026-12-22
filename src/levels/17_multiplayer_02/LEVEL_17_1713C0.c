/* RAC5 role
 * Symbol: func_1713C0
 * Name: CountHostileObjects
 * Kind: inferred
 * Subsystem: Multiplayer / Object query
 * Confidence: medium
 * Behavior: Collects up to 32 objects within a radius of the owner and
 *   removes two classes from the list: class 0x9A64B044 always, and class
 *   0xC7358C6B when func_037C18 returns 0 for its linked record and the owner.
 *   Returns the number of objects that remain.
 * Evidence: func_01A3D8 collects the objects around the position at 0x30
 *   with fixed filters, and the class id is the word at 0x24 of the class
 *   record. func_037C18 compares two actors; that it separates team members
 *   from opponents is an inference.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1713C0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1713C0 */
struct Kind {
    char pad[0x24];
    unsigned id;
};
struct Link {
    int *first;
};
struct Item {
    char pad[0x40];
    struct Kind *kind;
    char pad44[0x14];
    int **link;
};
struct Owner {
    char pad[0x30];
    char pos[1];
};
extern int func_01A3D8(struct Item **buf, int max, char *pos, int a, int b, int c, int d, float radius);
extern int func_037C18(const void *actor, const void *other);

int func_1713C0(struct Owner *owner, float radius)
{
    struct Item *buf[32];
    unsigned n;
    unsigned i;
    n = func_01A3D8(buf, 0x20, owner->pos, 0x129, 0x101, 6, 1, radius);
    for (i = 0; i < n; i++) {
        if (buf[i]->kind->id == 0xC7358C6B) {
            if (func_037C18(*buf[i]->link, owner) == 0)
                goto remove;
        }
        if (buf[i]->kind->id == 0x9A64B044) {
remove:
            buf[i] = buf[--n];
            i--;
        }
    }
    return n;
}
