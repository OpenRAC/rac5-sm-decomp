/* RAC5 role
 * Symbol: func_14B988
 * Name: TriggerViewerEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a white effect for the message's viewer only if the low flag is set
 *   and the message link matches the object's link.
 * Evidence: func_0DA6C8 receives a one-bit viewer mask from the message slot and
 *   parameters 5, 3.6 and 0.75. The triggering event is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x14CCA8
 */
typedef struct Rec {
    int link;
    char pad_04[0x5C];
    unsigned int flags;
} Rec;

typedef struct Obj {
    char pad_00[0x58];
    Rec *rec;
} Obj;

typedef struct Msg {
    int link;
    char pad_04[4];
    int slot;
} Msg;

extern void func_0DA6C8(int a, int b, unsigned int c, int d, int e, int f, unsigned int g, float f0, float f1, float f2);

void func_14B988(Obj *o, Msg *m)
{
    Rec *r = o->rec;

    if (r->flags & 1) {
        if (r->link == m->link) {
            func_0DA6C8(0, 0, 0xFFFFFFFFu, 0xAA, 7, 0, 1u << m->slot, 5.0f, 3.6f, 0.75f);
        }
    }
}
