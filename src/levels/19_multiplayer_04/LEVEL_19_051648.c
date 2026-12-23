/* RAC5 role
 * Symbol: func_051648
 * Name: FindTriggerVolumeAtPoint
 * Kind: descriptive
 * Subsystem: Collision / Trigger volumes
 * Confidence: medium
 * Behavior: Looks for the trigger volume that contains a point. It collects
 *   the registered proxies around the point from the two pools, tests the
 *   volume of every proxy of kind 7, then tests every record of the global
 *   list at D_001EB940. Returns the last record whose volume contains the
 *   point, or null.
 * Evidence: func_086B38 fills the list at D_001DE648 from the two pools at
 *   D_001DE578 with the point as both corners of the box, and func_076698 is
 *   the accepted point-in-volume test. What the word at 4 of a record stands
 *   for is not known. An unused local of 16 bytes keeps the frame layout; no
 *   instruction touches it.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x051648; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x051648 */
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

extern struct Rec D_001DE578[2];
extern struct Item **D_001DE648;
extern struct Ent *D_001EB940;
extern int func_086B38(struct Item **list, struct Rec *r, float *o, float *o2, int a, int b);
extern int func_076698(void *h, float *o);

static __inline__ void Pick(struct Ent **best, struct Ent *e, float *o)
{
    if (func_076698(e->h, o)) {
        *best = e;
    }
}

struct Ent *func_051648(float *o)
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
    list = D_001DE648;
    r = D_001DE578;
    do {
        list += func_086B38(list, r, o, o, 0x1FFF, 0x1430);
        r++;
    } while (r < D_001DE578 + 2);
    base = D_001DE648;
    n = list - base;
    p = base;
    end = p + n;
    for (; p != end; p++) {
        if ((*p)->kind == 7) {
            Pick(&best, (*p)->ent, o);
        }
    }
    for (e = D_001EB940; e != 0; e = e->next) {
        Pick(&best, e, o);
    }
    return best;
}
