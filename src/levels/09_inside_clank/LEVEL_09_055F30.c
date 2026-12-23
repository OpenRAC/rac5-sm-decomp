/* RAC5 role
 * Symbol: func_055F30
 * Name: FindTriggerVolumeAtPoint
 * Kind: descriptive
 * Subsystem: Collision / Trigger volumes
 * Confidence: medium
 * Behavior: Looks for the trigger volume that contains a point. It collects
 *   the registered proxies around the point from the two pools, tests the
 *   volume of every proxy of kind 7, then tests every record of the global
 *   list at D_00220690. Returns the last record whose volume contains the
 *   point, or null.
 * Evidence: func_0921F8 fills the list at D_00216F48 from the two pools at
 *   D_00216E78 with the point as both corners of the box, and func_0810E8 is
 *   the accepted point-in-volume test. What the word at 4 of a record stands
 *   for is not known. An unused local of 16 bytes keeps the frame layout; no
 *   instruction touches it.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x055F30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x055F30 */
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

extern struct Rec D_00216E78[2];
extern struct Item **D_00216F48;
extern struct Ent *D_00220690;
extern int func_0921F8(struct Item **list, struct Rec *r, float *o, float *o2, int a, int b);
extern int func_0810E8(void *h, float *o);

static __inline__ void Pick(struct Ent **best, struct Ent *e, float *o)
{
    if (func_0810E8(e->h, o)) {
        *best = e;
    }
}

struct Ent *func_055F30(float *o)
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
    list = D_00216F48;
    r = D_00216E78;
    do {
        list += func_0921F8(list, r, o, o, 0x1FFF, 0x1430);
        r++;
    } while (r < D_00216E78 + 2);
    base = D_00216F48;
    n = list - base;
    p = base;
    end = p + n;
    for (; p != end; p++) {
        if ((*p)->kind == 7) {
            Pick(&best, (*p)->ent, o);
        }
    }
    for (e = D_00220690; e != 0; e = e->next) {
        Pick(&best, e, o);
    }
    return best;
}
