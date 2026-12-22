/* RAC5 role
 * Symbol: func_06F940
 * Name: ShutDownObject
 * Kind: descriptive
 * Subsystem: Objects / Lifetime
 * Confidence: high
 * Behavior: Shuts down an active object and does nothing for an inactive
 *   one. Stops its positional sounds, calls the release callback of its class,
 *   lowers the active count of the class and clears the active flag. When the
 *   class data has flag 0x80 it ends the object at once with func_06FA20;
 *   otherwise it sets flags 2 and 4 and raises the count of ended objects. The
 *   second argument is not read.
 * Evidence: func_0751F0 stops the looping sounds of the object. The
 *   single-player version of this function has the same steps and uses its
 *   second argument to report the end of some objects. All callers pass 0 or
 *   1. The names of the two counters follow from their use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06F940; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x06F940 */
typedef struct Obj Obj;

typedef struct {
    char pad0[0x3C];
    int flags;
} Info;

typedef struct {
    char pad0[0x10];
    Info *info;
    char pad14[4];
    void (*fn)(Obj *);
    char pad1C[0x24];
    unsigned short c40;
    unsigned short c42;
} Link;

struct Obj {
    char pad0[0x40];
    Link *link;
    char pad44[0x20];
    int flags;
};

extern void func_0751F0(Obj *o);
extern void func_06FA20(Obj *o);

void func_06F940(Obj *o, int unused)
{
    if (o->flags & 1) {
        func_0751F0(o);
        o->link->fn(o);
        if (o->flags & 1) {
            if (o->link) {
                o->link->c40--;
            }
        }
        o->flags &= ~1;
        if (o->link->info && (o->link->info->flags & 0x80)) {
            func_06FA20(o);
        } else {
            if (!(o->flags & 6)) {
                if (o->link) {
                    o->link->c42++;
                }
            }
            o->flags |= 6;
        }
    }
}
