/* RAC5 role
 * Symbol: func_052980
 * Name: FindTriggerVolumeAtPoint
 * Kind: descriptive
 * Subsystem: Collision / Trigger volumes
 * Confidence: medium
 * Behavior: Looks for the trigger volume that contains a point. It collects
 *   the registered proxies around the point from the two pools, tests the
 *   volume of every proxy of kind 7, then tests every record of the global
 *   list at D_00204E10. Returns the last record whose volume contains the
 *   point, or null.
 * Evidence: func_08E8A0 fills the list at D_001FB6C8 from the two pools at
 *   D_001FB5F8 with the point as both corners of the box, and func_07E278 is
 *   the accepted point-in-volume test. What the word at 4 of a record stands
 *   for is not known. An unused local of 16 bytes keeps the frame layout; no
 *   instruction touches it.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x052980; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x052980 */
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

extern struct Rec D_001FB5F8[2];
extern struct Item **D_001FB6C8;
extern struct Ent *D_00204E10;
extern int func_08E8A0(struct Item **list, struct Rec *r, float *o, float *o2, int a, int b);
extern int func_07E278(void *h, float *o);

static __inline__ void Pick(struct Ent **best, struct Ent *e, float *o)
{
    if (func_07E278(e->h, o)) {
        *best = e;
    }
}

struct Ent *func_052980(float *o)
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
    list = D_001FB6C8;
    r = D_001FB5F8;
    do {
        list += func_08E8A0(list, r, o, o, 0x1FFF, 0x1430);
        r++;
    } while (r < D_001FB5F8 + 2);
    base = D_001FB6C8;
    n = list - base;
    p = base;
    end = p + n;
    for (; p != end; p++) {
        if ((*p)->kind == 7) {
            Pick(&best, (*p)->ent, o);
        }
    }
    for (e = D_00204E10; e != 0; e = e->next) {
        Pick(&best, e, o);
    }
    return best;
}
