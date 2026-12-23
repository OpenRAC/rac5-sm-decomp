/* LEVEL_18:0x155560 -- placement copy of LEVEL_16_1590B8.c: when the linked record's flag is set and the passed owner matches its owner, starts the effect with the owner's id minus one. */
typedef struct Owner { char pad00[0xF4]; int w_F4; } Owner;
typedef struct Rec { char pad00[0xC]; unsigned int flags; Owner *owner; } Rec;
typedef struct Obj { char pad00[0x58]; Rec *f58; } Obj;
extern char D_001D5880[];
extern void func_0A1178(unsigned int mode, void *first, int second, unsigned int third);
void func_155560(Obj *o, Owner **pp)
{
    Rec *r = o->f58;
    Owner *w;
    if (r->flags & 1) {
        w = *pp;
        if (w == r->owner) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0A1178(w->w_F4 - 1, D_001D5880, -0x3F, 0xFFFFFFFFu);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_155560
 * Name: ShowJumpPadHint
 * Kind: descriptive
 * Subsystem: Multiplayer / Jump pad
 * Confidence: high
 * Behavior: Gives the jump pad hint to a player. When the pad is marked and
 *   the player of the current view is the one who stands on it, message
 *   -0x3F with the voice line hd49_jump_pad is shown to him, only the first
 *   time.
 * Evidence: The class JumpPad has this address in its slot at 0x60. The
 *   object update at LEVEL_16:0x070948 calls that slot for every active
 *   object once for each player and passes a record that begins with the
 *   player. LEVEL_16:0x158CC8, called by JumpPad::update, marks the pad and
 *   stores a player who is on it but not in state 3, and the callback at
 *   0x64 clears the mark. func_0A1178 shows a message only once for each
 *   player.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x155560; 4 complete USA placements
 *   share this behavior
 */
