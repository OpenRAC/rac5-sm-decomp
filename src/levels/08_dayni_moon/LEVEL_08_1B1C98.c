/* RAC5 role
 * Symbol: func_1B1C98
 * Name: ReplaceQueuedObjects
 * Kind: descriptive
 * Subsystem: Gameplay / Boss phase objects
 * Confidence: medium
 * Behavior: Uses the low byte of a packed state word to select one of the
 *   slot lists at D_0026F818. For every slot in that list it creates a
 *   replacement for the stored object with func_189710, stores the result in
 *   the slot and starts the old object's end state with func_189648. It then
 *   drops the consumed byte from the state word, sets the owner's timer to 30
 *   and picks mode 1 while more bytes remain or mode 4 when the word is empty.
 * Evidence: func_189710 looks up the class with tag 0x75CAA72C and creates
 *   an object from the old one; func_189648 sets that object's mode to 2 and
 *   its timer to 15. Which enemy or phase the lists describe is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B1C98; one complete USA placement
 */

/* LEVEL_08.REL:0x1B1C98 */
struct Set {
    int *list;
    unsigned count;
};
struct Data {
    char pad[0x104];
    unsigned state;
    char pad108[0xD4];
    char *tab[1];
};
struct Own {
    char pad[0x46];
    unsigned char mode;
    char pad47[0x11];
    struct Data *data;
    char pad5c[0x14];
    float timer;
};
extern struct Set D_0026F818[];
extern char *func_189710(char *arg);
extern void func_189648(char *s2);

void func_1B1C98(struct Own *o)
{
    struct Data *d = o->data;
    struct Set *s;
    unsigned k;
    unsigned i;
    int slot;
    char *old;

    k = (unsigned char)d->state - 1;
    s = &D_0026F818[k];
    for (i = 0; i < s->count; i++) {
        slot = s->list[i];
        old = d->tab[slot];
        d->tab[slot] = func_189710(old);
        func_189648(old);
    }
    d->state >>= 8;
    o->timer = 30.0f;
    if (d->state != 0)
        o->mode = 1;
    else
        o->mode = 4;
}
