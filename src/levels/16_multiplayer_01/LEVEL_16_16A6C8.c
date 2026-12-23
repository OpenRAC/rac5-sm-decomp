/* LEVEL_16:0x16A6C8 -- when the linked record is flagged and its owner is the one named by the key, calls the helper with the owner's counter minus one. */
typedef struct {
    char pad0[0xF4];
    int counter;
} Owner;

typedef struct {
    Owner *owner;
    char pad4[0x1C - 4];
    unsigned int flags;
} Link;

typedef struct {
    char pad0[0x58];
    Link *link;
} Obj;

extern char D_001D6C08[];
extern void func_0A2180(int a, char *b, int c, unsigned int d);

void func_16A6C8(Obj *o, Owner **key)
{
    Link *l = o->link;

    if (l->flags & 1) {
        if (l->owner == *key) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0A2180(l->owner->counter - 1, D_001D6C08, -0x5F, 0xFFFFFFFFu);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_16A6C8
 * Name: ShowDeliverCellHint
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: high
 * Behavior: Gives the hint to deliver a power cell. When the spawner has
 *   just handed out a cell and the player of the current view is the one
 *   who got it, message -0x5F with the voice line mp15_deliver_cell is
 *   shown to him, only the first time.
 * Evidence: The class PowerCellSpawner has this address in its slot at
 *   0x60. The object update at LEVEL_16:0x070948 calls that slot for every
 *   active object once for each player and passes a record that begins with
 *   the player. The accepted LEVEL_16:0x16A568 sets the mark when the
 *   spawner enters state 2, and the callback at 0x64 clears it. func_0A2180
 *   shows a message only once for each player.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16A6C8; one complete USA placement
 */
