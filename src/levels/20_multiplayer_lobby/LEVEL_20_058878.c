/* RAC5 role
 * Symbol: func_058878
 * Name: FindTrackedEntryByOwner
 * Kind: descriptive
 * Subsystem: Multiplayer / Tracked entries
 * Confidence: high
 * Behavior: Searches the table of active entries for the one that belongs to
 *   the given object. Returns a pointer to that entry, or 0 when the object
 *   has none.
 * Evidence: D_00143FE8 is an array of 28-byte entries whose first word is
 *   the owner, and D_001061F4 is the number of entries in use: the accepted
 *   LEVEL_16_065F90 removes an entry by copying the last one over it. The
 *   accepted LEVEL_01_0751B0 contains the same search for the single player
 *   level. The purpose of the entries is not established here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x058878; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x058878 */
typedef struct Obj Obj;

typedef struct {
    Obj *owner;
    float count;
    float initial_count;
    void (*on_tick)(Obj *);
    int effect;
    void *effect_context;
    int index;
} TrackedEntry;

extern int D_001061F4;
extern TrackedEntry D_00143FE8[];

TrackedEntry *func_058878(Obj *owner)
{
    TrackedEntry *entry;
    TrackedEntry *end = D_00143FE8 + D_001061F4;

    for (entry = D_00143FE8; entry != end; ++entry) {
        if (entry->owner == owner)
            return entry;
    }
    return 0;
}
