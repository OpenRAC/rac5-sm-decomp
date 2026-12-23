/* LEVEL_17:0x1525E0 -- placement copy of LEVEL_16_15A1F8.c: like the neighbouring handler, with the flag and owner in the second slot of the linked record. */
typedef struct Owner { char pad00[0xF4]; int w_F4; } Owner;
typedef struct Rec { char pad00[0x18]; unsigned int flags; Owner *owner; } Rec;
typedef struct Obj { char pad00[0x58]; Rec *f58; } Obj;
extern char D_001C72A0[];
extern void func_0A1660(unsigned int mode, void *first, int second, unsigned int third);
void func_1525E0(Obj *o, Owner **pp)
{
    Rec *r = o->f58;
    if (r->flags & 1) {
        Owner *w = r->owner;
        if (w == *pp) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0A1660(w->w_F4 - 1, D_001C72A0, -0x63, 0xFFFFFFFFu);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_1525E0
 * Name: ShowLowerForcefieldHint
 * Kind: descriptive
 * Subsystem: Multiplayer / Force field
 * Confidence: high
 * Behavior: Tells a player how a force field goes away. When the field is
 *   marked and the player of the current view is the one who touched it,
 *   message -0x63 with the voice line mp22_lower_forcefield is shown to
 *   him, only the first time.
 * Evidence: The class LevelMP01Forcefield has this address in its slot at
 *   0x60. The object update at LEVEL_16:0x070948 calls that slot for every
 *   active object once for each player and passes a record that begins with
 *   the player. LEVEL_16:0x159FC8 sets the mark and the player on contact,
 *   and the callback at 0x64 clears the mark. func_0A1660 shows a message
 *   only once for each player.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1525E0; 2 complete USA placements
 *   share this behavior
 */
