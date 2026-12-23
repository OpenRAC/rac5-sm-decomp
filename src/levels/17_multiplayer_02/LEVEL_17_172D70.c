/* LEVEL_17:0x172D70 -- placement copy of LEVEL_16_17F728.c: when the object's record is flagged and its first link is the given owner, reports that owner's index to the shared helper. */
typedef struct Link {
    char pad_00[0xF4];
    int index;
} Link;

typedef struct Rec {
    Link *link;
    char pad_04[0x28];
    unsigned int flags;
} Rec;

typedef struct Obj {
    char pad_00[0x58];
    Rec *rec;
} Obj;

extern char D_001CA318[];
extern void func_0A7488(int index, int previous, int id);
void func_172D70(Obj *o, Link **owner)
{
    Rec *r = o->rec;
    if (r->flags & 1) {
        if (r->link == *owner) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0A7488(r->link->index - 1, (int)D_001CA318, 0x67D);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_172D70
 * Name: ShowWeaponPackHint
 * Kind: descriptive
 * Subsystem: Multiplayer / Weapon pack
 * Confidence: medium
 * Behavior: Gives a message about a weapon pack to a player. When the pack
 *   is marked and the player of the current view is the one stored in it,
 *   he hears the voice line mp_all_weappack and gets text 0x67D on his hint
 *   line.
 * Evidence: The class WeaponPack has this address in its slot at 0x60. The
 *   object update at LEVEL_16:0x070948 calls that slot for every active
 *   object once for each player and passes a record that begins with the
 *   player. The callback at 0x64 clears the mark. None of the functions of
 *   the pack was found to set the mark, and what the text says is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x172D70; 4 complete USA placements
 *   share this behavior
 */
