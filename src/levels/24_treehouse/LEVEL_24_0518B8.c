/* RAC5 role
 * Symbol: func_0518B8
 * Name: CollectTouchTargets
 * Kind: descriptive
 * Subsystem: Actor / Collision
 * Confidence: high
 * Behavior: Collects the objects within a radius of a point and sorts the
 *   ones of three classes into three lists of at most 8, 16 and 32 entries.
 *   Starts with empty lists and ignores objects of other classes.
 * Evidence: func_01A9D8 returns up to 64 objects around the point. The class
 *   is the key at 0x24 of the class record of an object. The caller passes the
 *   middle of the movement of an actor with half its length as radius, and
 *   uses the first two lists as hazards and pushing objects. The class names
 *   behind the three keys are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0518B8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0518B8 */
struct Info058778 {
    char pad0[0x24];
    unsigned int key;
};

struct Item058778 {
    char pad0[0x40];
    struct Info058778 *info;
};

struct Lists058778 {
    struct Item058778 *l0[8];
    unsigned int n0;
    struct Item058778 *l1[16];
    unsigned int n1;
    struct Item058778 *l2[32];
    unsigned int n2;
};

extern unsigned int func_01A9D8(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);

void func_0518B8(struct Lists058778 *s, const float *position, float range)
{
    struct Item058778 *buf[64];
    struct Item058778 **pp;
    struct Item058778 **end;
    int n;

    s->n0 = 0;
    s->n1 = 0;
    s->n2 = 0;
    n = func_01A9D8(buf, 0x40, position, 0x1C7F, 0x1411, range, 0x10, 0);
    end = buf + n;
    for (pp = buf; pp != end; pp++) {
        struct Item058778 *p;

        p = *pp;
        switch (p->info->key) {
        case 0x5E139936:
            if (s->n0 < 8) {
                s->l0[s->n0] = p;
                s->n0 = s->n0 + 1;
            }
            break;
        case 0x2A3547B7:
            if (s->n1 < 16) {
                s->l1[s->n1] = p;
                s->n1 = s->n1 + 1;
            }
            break;
        case 0x663778B5:
            if (s->n2 < 32) {
                s->l2[s->n2] = p;
                s->n2 = s->n2 + 1;
            }
            break;
        }
    }
}
