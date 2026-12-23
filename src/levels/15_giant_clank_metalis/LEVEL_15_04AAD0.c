/* RAC5 role
 * Symbol: func_04AAD0
 * Name: FindTriggerVolumeAtPoint
 * Kind: descriptive
 * Subsystem: Collision / Trigger volumes
 * Confidence: medium
 * Behavior: Looks for the trigger volume that contains a point. It collects
 *   the registered proxies around the point from the two pools, tests the
 *   volume of every proxy of kind 7, then tests every record of the global
 *   list at D_00181040. Returns the last record whose volume contains the
 *   point, or null.
 * Evidence: func_079960 fills the list at D_00177948 from the two pools at
 *   D_00177878 with the point as both corners of the box, and func_069778 is
 *   the accepted point-in-volume test. What the word at 4 of a record stands
 *   for is not known. An unused local of 16 bytes keeps the frame layout; no
 *   instruction touches it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x04AAD0, LEVEL_21.REL + 0x04AAD0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x04AAD0 */
struct Ent {
    void *h;
    int pad_04;
    struct Ent *next;
};
struct Item {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    struct Ent *ent;
};
struct Rec { char pad_00[0x68]; };

extern struct Rec D_00177878[2];
extern struct Item **D_00177948;
extern struct Ent *D_00181040;
extern int func_079960(struct Item **list, struct Rec *r, float *o, float *o2, int a, int b);
extern int func_069778(void *h, float *o);

static __inline__ void Pick(struct Ent **best, struct Ent *e, float *o)
{
    if (func_069778(e->h, o)) {
        *best = e;
    }
}

struct Ent *func_04AAD0(float *o)
{
    struct Item **list;
    struct Item **p;
    struct Item **end;
    struct Item **base;
    int n;
    struct Rec *r;
    struct Ent *best;
    int spare[4]; /* unused; the retail frame reserves these 16 bytes */
    struct Ent *e;

    best = 0;
    list = D_00177948;
    r = D_00177878;
    do {
        list += func_079960(list, r, o, o, 0x1FFF, 0x1430);
        r++;
    } while (r < D_00177878 + 2);
    base = D_00177948;
    n = list - base;
    p = base;
    end = p + n;
    for (; p != end; p++) {
        if ((*p)->kind == 7) {
            Pick(&best, (*p)->ent, o);
        }
    }
    for (e = D_00181040; e != 0; e = e->next) {
        Pick(&best, e, o);
    }
    return best;
}
