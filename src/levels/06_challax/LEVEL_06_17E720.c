/* RAC5 role
 * Symbol: func_17E720
 * Name: ActivateMapCutscene
 * Kind: descriptive
 * Subsystem: Cutscenes / Map
 * Confidence: high
 * Behavior: Turns the stored references of the cutscene object into
 *   addresses: a base object, three sections, six pieces, three extras and
 *   three linked objects. It stops and returns 0 as soon as one is missing. It
 *   then clears the visible bit of the three sections. When a selected record
 *   flag is set it also releases and hides the base object and the pieces, and
 *   sets bit 0x10 in the object's flags. Finally it resets the step, marks the
 *   references as ready, registers entry 13 and returns 1.
 * Evidence: The class table names this slot Lvl06MapCutscene::activate. The
 *   references are offsets added to D_001F5994, and a linked object counts as
 *   missing when its class pointer is empty. What the flag at offset 0x31
 *   records is still unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17E720; one complete USA placement
 */

/* LEVEL_06.REL:0x17E720 */
typedef struct {
    char pad00[0x53];
    unsigned char draw_flags;
    char pad54[0x61 - 0x54];
    unsigned char show_flags;
} Part;

typedef struct {
    Part *base;
    Part *sections[3];
    Part *pieces[6];
    Part *extras[3];
    Part *linked_34;
    char pad38[0x50 - 0x38];
    Part *linked_50;
    Part *linked_54;
    char pad58[4];
    unsigned char ready;
} Refs;

typedef struct {
    char pad00[0x46];
    unsigned char step;
    char pad47[0x54 - 0x47];
    Refs *refs;
    char pad58[0x64 - 0x58];
    unsigned int flags;
} Obj;

/* The pieces start at the fifth pointer of the reference block. */
enum { FIRST_PIECE = 4 };

extern char *D_001F5994;
extern int func_0258B8(int offset, unsigned char mask);
extern void func_07D740(Part *p);
extern void func_07CE78(Part *p);
extern void func_0E8808(int id);

static __inline__ int Relocate(Part **slot)
{
    int v = (int)*slot;

    if (v == 0)
        return 0;
    *slot = (Part *)(D_001F5994 + v);
    return 1;
}

static __inline__ int Resolve(Part **slot)
{
    int v = (int)*slot;
    char *p;

    if (v == 0)
        return 0;
    p = D_001F5994 + v;
    if (*(int *)(p + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (Part *)p;
    return 1;
}

static __inline__ int RelocateAt(Part **list, unsigned int i)
{
    int v = (int)list[i];

    if (v == 0)
        return 0;
    list[i] = (Part *)(D_001F5994 + v);
    return 1;
}

static __inline__ void Hide(Part *p)
{
    p->show_flags &= ~1;
}

int func_17E720(Obj *o)
{
    Refs *r = o->refs;
    unsigned int i;
    unsigned int k;

    if (!Relocate(&r->base))
        return 0;
    if (!Relocate(&r->sections[0]))
        return 0;
    if (!Relocate(&r->sections[1]))
        return 0;
    if (!Relocate(&r->sections[2]))
        return 0;
    if (!Resolve(&r->linked_34))
        return 0;
    for (i = 0; i < 6; i++) {
        if (!RelocateAt((Part **)r, FIRST_PIECE + i))
            return 0;
        if (i < 3) {
            if (!Relocate(&r->extras[i]))
                return 0;
        }
    }
    if (!Resolve(&r->linked_50))
        return 0;
    if (!Resolve(&r->linked_54))
        return 0;
    Hide(r->sections[0]);
    Hide(r->sections[1]);
    Hide(r->sections[2]);
    if (func_0258B8(0x31, 0xFF)) {
        func_07D740(r->base);
        Hide(r->base);
        func_07D740(r->sections[0]);
        func_07D740(r->sections[1]);
        func_07D740(r->sections[2]);
        for (k = 0; k < 6; k++) {
            func_07D740(r->pieces[k]);
            Hide(r->pieces[k]);
            if (k < 3) {
                func_07CE78(r->extras[k]);
                r->extras[k]->draw_flags &= ~1;
            }
        }
        o->flags |= 0x10;
    }
    o->step = 0;
    r->ready = 1;
    func_0E8808(0xD);
    return 1;
}
