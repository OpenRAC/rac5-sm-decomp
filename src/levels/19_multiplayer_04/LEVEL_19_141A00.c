/* RAC5 role
 * Symbol: func_141A00
 * Name: UpdateDeathTrigger
 * Kind: descriptive
 * Subsystem: Moby / DeathTrigger
 * Confidence: high
 * Behavior: Skips one update when the done byte is set, and does nothing
 *   while the test point matches the excluded list. Requests action 0x2C for
 *   each player below the height limit. Unless a byte suppresses it, also
 *   requests the action for each player whose match with the second list
 *   agrees with the record's mode.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the update callback of DeathTrigger. func_113490
 *   returns the first or second player. func_17B308 searches a pointer table
 *   and func_037870 accepts a request value in a fixed window, so 0x2C is the
 *   death request. The second loop does not test for a missing player.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x141A00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x141A00 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
} Moby;

typedef struct {
    void *a;
    void *b;
    unsigned char mode;
    char pad[3];
    float range;
} Sub;

typedef struct {
    char pad[0x45];
    unsigned char quiet;
    unsigned char done;
    char pad2[0x54 - 0x47];
    Sub *sub;
} Obj;

extern Moby D_001E4210;
extern Moby *func_113490(int i);
extern void *func_17B308(void *c, void *key);
extern void func_037870(Moby *e, int n);

static __inline__ Vec4 *PosOf(Moby *m)
{
    return &m->pos;
}

void func_141A00(Obj *o)
{
    Sub *s;
    Moby *e;
    Moby *g;
    unsigned int i;
    unsigned int j;
    int found;

    if (o->done != 0) {
        o->done = 0;
        return;
    }
    s = o->sub;
    if (s->b != 0) {
        if (func_17B308(s->b, PosOf(&D_001E4210)) != 0)
            return;
    }
    i = 0;
    do {
        e = func_113490(i);
        if (e != 0) {
            if (e->pos.y < s->range)
                func_037870(e, 0x2C);
        }
        i++;
    } while (i < 2);
    if (s->a != 0) {
        for (j = 0; j < 2; j++) {
            g = func_113490(j);
            found = func_17B308(s->a, PosOf(g)) != 0;
            if ((found && s->mode != 0) || (!found && s->mode == 0)) {
                if (o->quiet == 0)
                    func_037870(g, 0x2C);
            }
        }
    }
}
