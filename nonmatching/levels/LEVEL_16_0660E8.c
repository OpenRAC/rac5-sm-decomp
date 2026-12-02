/*
 * Multiplayer placement of the owner lookup already present in
 * LEVEL_01_0751B0.c. Each entry uses a 28-byte stride.
 * The default pinned route links 80 exact bytes in level 16. In levels 17
 * through 20, literal bindings differ first at +0, +8, +8 and +0.
 * A diagnostic link with the two packed data bindings reproduces each body.
 * Revisit after reviewing the caller types and adding verified data bindings
 * for the active entry count and the tracked entry array.
 */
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

extern int D_001A3B14;
extern TrackedEntry D_001EC780[];

TrackedEntry *func_0660E8(Obj *owner)
{
    TrackedEntry *entry;
    TrackedEntry *end = D_001EC780 + D_001A3B14;

    for (entry = D_001EC780; entry != end; ++entry) {
        if (entry->owner == owner)
            return entry;
    }
    return 0;
}
