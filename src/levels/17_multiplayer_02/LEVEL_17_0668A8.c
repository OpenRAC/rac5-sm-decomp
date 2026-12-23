/* RAC5 role
 * Symbol: func_0668A8
 * Name: FindTrackedEntryByOwner
 * Kind: descriptive
 * Subsystem: Multiplayer / Tracked entries
 * Confidence: high
 * Behavior: Searches the table of active entries for the one that belongs to
 *   the given object. Returns a pointer to that entry, or 0 when the object
 *   has none.
 * Evidence: D_001DDA80 is an array of 28-byte entries whose first word is
 *   the owner, and D_00197114 is the number of entries in use: the accepted
 *   LEVEL_16_065F90 removes an entry by copying the last one over it. The
 *   accepted LEVEL_01_0751B0 contains the same search for the single player
 *   level. The purpose of the entries is not established here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0668A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0668A8 */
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

extern int D_00197114;
extern TrackedEntry D_001DDA80[];

TrackedEntry *func_0668A8(Obj *owner)
{
    TrackedEntry *entry;
    TrackedEntry *end = D_001DDA80 + D_00197114;

    for (entry = D_001DDA80; entry != end; ++entry) {
        if (entry->owner == owner)
            return entry;
    }
    return 0;
}
