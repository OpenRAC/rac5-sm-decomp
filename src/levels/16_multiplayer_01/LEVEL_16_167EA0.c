/* LEVEL_16:0x167EA0 -- posts up to three screen-text requests for the player that owns this record, one per active flag. */
struct Player_167EA0 {
    char pad00[0xF4];
    int index;
};

struct Info_167EA0 {
    struct Player_167EA0 *player;
    char pad04[0x3C];
    unsigned int flags;
};

struct Obj_167EA0 {
    char pad00[0x58];
    struct Info_167EA0 *info;
};

extern char D_001D6630[];
extern char D_001D6648[];
extern char D_001D6660[];
extern void func_0A2180(int a0, void *a1, int a2, unsigned int a3);

void func_167EA0(struct Obj_167EA0 *o, struct Player_167EA0 **who)
{
    struct Info_167EA0 *i;

    i = o->info;
    if (i->flags != 0) {
        if (i->flags & 4) {
            if (i->player == *who) {
                func_0A2180(i->player->index - 1, D_001D6630, -0x2F, 0xFFFFFFFFu);
            }
        }
        if (i->flags & 2) {
            if (i->player == *who) {
                func_0A2180(i->player->index - 1, D_001D6648, -0x30, 0xFFFFFFFFu);
            }
        }
        if (i->flags & 2) {
            if (i->player == *who) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                    func_0A2180(i->player->index - 1, D_001D6660, -0x60, 0xFFFFFFFFu);
                } while (0);
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_167EA0
 * Name: ShowPowerCellHints
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: high
 * Behavior: Gives hints to the player who carries a power cell. When he is
 *   the player of the current view, a cell near the generator of the other
 *   team brings message -0x2F, wrong generator, and a cell near his own
 *   full generator brings the messages -0x30, full generator, and -0x60
 *   about the radiation. Each message is shown only once.
 * Evidence: The class PowerCell has this address in its slot at 0x60. The
 *   object update at LEVEL_16:0x070948 calls that slot for every active
 *   object once for each player and passes a record that begins with the
 *   player. LEVEL_16:0x166AC0 sets the marks 4 and 2 when the carrier is
 *   within 2.5 units of a canister that has the other team or no free
 *   place. The strings are mp01_wrong_generator, mp02_full_generator and
 *   mp16_monitor_radiation, and func_0A2180 shows a message only once for
 *   each player.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x167EA0; one complete USA placement
 */
