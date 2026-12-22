/* RAC5 role
 * Symbol: func_020CE0
 * Name: SetGadgetHidden
 * Kind: inferred
 * Subsystem: Multiplayer / Player gadgets
 * Confidence: medium
 * Behavior: Switches the gadget state of a player record. With a nonzero
 *   mode, state 12 changes to state 2 and func_020118 restarts the gadget.
 *   With mode 0, any other state changes to 12, the attached part is shut down
 *   and released, two words and a byte are cleared, and one flag bit is
 *   removed.
 * Evidence: func_06F008 shuts the part down and func_06F0E8 ends it when it
 *   is marked. func_020118 updates the gadget transition of the player. That
 *   state 12 means hidden is an inference.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x020CE0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x020CE0 */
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

extern void func_020118(Rec *r, float t);
extern void func_06F008(Part *p, int mode);
extern void func_06F0E8(Part *p);

void func_020CE0(Rec *r, int mode)
{
    Part *part;

    if (mode != 0) {
        if (r->state == 12) {
            r->state = 2;
            func_020118(r, 0.0f);
        }
    } else {
        if (r->state != 12) {
            part = (Part *)r->link;
            r->state = 12;
            if (part != 0) {
                func_06F008(part, 1);
                if ((part->flags & 6) != 0) {
                    func_06F0E8(part);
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
