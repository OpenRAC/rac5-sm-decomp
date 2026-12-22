/* RAC5 role
 * Symbol: func_0212D8
 * Name: SetGadgetHidden
 * Kind: inferred
 * Subsystem: Multiplayer / Player gadgets
 * Confidence: medium
 * Behavior: Switches the gadget state of a player record. With a nonzero
 *   mode, state 12 changes to state 2 and func_020710 restarts the gadget.
 *   With mode 0, any other state changes to 12, the attached part is shut down
 *   and released, two words and a byte are cleared, and one flag bit is
 *   removed.
 * Evidence: func_06F9A8 shuts the part down and func_06FA88 ends it when it
 *   is marked. func_020710 updates the gadget transition of the player. That
 *   state 12 means hidden is an inference.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0212D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0212D8 */
typedef struct Rec Rec;

struct Rec {
    char pad_000[0x5A4];
    int link;
    char pad_5A8[0x960 - 0x5A8];
    long long flags;
    char pad_968[0x9A4 - 0x968];
    int w9A4;
    char pad_9A8[0x9C0 - 0x9A8];
    int w9C0;
    int state;
    char pad_9C8[0x9CD - 0x9C8];
    unsigned char b9CD;
};

typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Part;

extern void func_020710(Rec *r, float t);
extern void func_06F9A8(Part *p, int mode);
extern void func_06FA88(Part *p);

void func_0212D8(Rec *r, int mode)
{
    Part *part;

    if (mode != 0) {
        if (r->state == 12) {
            r->state = 2;
            func_020710(r, 0.0f);
        }
    } else {
        if (r->state != 12) {
            part = (Part *)r->link;
            r->state = 12;
            if (part != 0) {
                func_06F9A8(part, 1);
                if ((part->flags & 6) != 0) {
                    func_06FA88(part);
                }
                r->link = 0;
            }
            r->w9A4 = 0;
            r->w9C0 = 0;
            r->b9CD = 0;
            r->flags &= -8796093022209LL;
        }
    }
}
