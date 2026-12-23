/* RAC5 role
 * Symbol: func_0662D8
 * Name: FindTrackedEntryByOwner
 * Kind: descriptive
 * Subsystem: Multiplayer / Tracked entries
 * Confidence: high
 * Behavior: Searches the table of active entries for the one that belongs to
 *   the given object. Returns a pointer to that entry, or 0 when the object
 *   has none.
 * Evidence: D_001EC900 is an array of 28-byte entries whose first word is
 *   the owner, and D_001A4C94 is the number of entries in use: the accepted
 *   LEVEL_16_065F90 removes an entry by copying the last one over it. The
 *   accepted LEVEL_01_0751B0 contains the same search for the single player
 *   level. The purpose of the entries is not established here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0662D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0662D8 */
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

extern int D_001A4C94;
extern TrackedEntry D_001EC900[];

TrackedEntry *func_0662D8(Obj *owner)
{
    TrackedEntry *entry;
    TrackedEntry *end = D_001EC900 + D_001A4C94;

    for (entry = D_001EC900; entry != end; ++entry) {
        if (entry->owner == owner)
            return entry;
    }
    return 0;
}
