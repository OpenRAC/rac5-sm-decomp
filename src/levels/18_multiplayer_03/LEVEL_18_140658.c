/* RAC5 role
 * Symbol: func_140658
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
 *   names this function as the update callback of DeathTrigger. func_111AA0
 *   returns the first or second player. func_17ECA8 searches a pointer table
 *   and func_036E20 accepts a request value in a fixed window, so 0x2C is the
 *   death request. The second loop does not test for a missing player.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x140658; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x140658 */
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

extern Moby D_001E4410;
extern Moby *func_111AA0(int i);
extern void *func_17ECA8(void *c, void *key);
extern void func_036E20(Moby *e, int n);

static __inline__ Vec4 *PosOf(Moby *m)
{
    return &m->pos;
}

void func_140658(Obj *o)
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
        if (func_17ECA8(s->b, PosOf(&D_001E4410)) != 0)
            return;
    }
    i = 0;
    do {
        e = func_111AA0(i);
        if (e != 0) {
            if (e->pos.y < s->range)
                func_036E20(e, 0x2C);
        }
        i++;
    } while (i < 2);
    if (s->a != 0) {
        for (j = 0; j < 2; j++) {
            g = func_111AA0(j);
            found = func_17ECA8(s->a, PosOf(g)) != 0;
            if ((found && s->mode != 0) || (!found && s->mode == 0)) {
                if (o->quiet == 0)
                    func_036E20(g, 0x2C);
            }
        }
    }
}
