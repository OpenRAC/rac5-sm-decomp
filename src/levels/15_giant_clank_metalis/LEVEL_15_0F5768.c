/* RAC5 role
 * Symbol: func_0F5768
 * Name: FindObjectSlotNumber
 * Kind: inferred
 * Subsystem: Resources / Slot table
 * Confidence: medium
 * Behavior: Returns the slot number of an object plus 6, or -1. Looks up the
 *   type of the object in the five handlers of D_0016F368 and uses the number
 *   that the handler returns. When the handler returns a negative number, it
 *   compares the id of the object with the hashed slot name of each of 1024
 *   slots.
 * Evidence: func_0D4D38 builds the same hash from the name D_0016F168 and
 *   the slot number as the function that fills the table. The meaning of the
 *   offset 6 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F5768, LEVEL_21.REL + 0x0F5768; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F5768 */
struct Info {
    char pad0[0x24];
    int type;
    struct Handler *h;
};
struct Obj {
    char pad0[0x40];
    struct Info *info;
    char pad44[0x18];
    int id;
};
struct Handler {
    int key;
    int pad;
    int (*fn)(struct Obj *o);
};
extern struct Handler D_0016F368[5];
extern char D_0016F168[];
extern int func_0D4D38(unsigned int hash, const char *name, ...);

int func_0F5768(struct Obj *o)
{
    int i;
    int r;
    int want;
    int n;
    int type;
    struct Handler *h;

    if (!o)
        return -1;
    type = o->info->type;
    for (i = 0; i < 5; i++) {
        if (type == D_0016F368[i].key)
            break;
    }
    if (i == 5)
        return -1;
    h = &D_0016F368[i];
    r = h->fn(o);
    if (r >= 0)
        return r + 6;
    want = o->id;
    for (n = 0; n < 0x400; n++) {
        if (want == func_0D4D38(0xE217458D, D_0016F168, n))
            return n + 6;
    }
    return -1;
}
