/* RAC5 role
 * Symbol: func_1941B0
 * Name: UpdateLevel04Crane
 * Kind: descriptive
 * Subsystem: Moby / Level04Crane
 * Confidence: high
 * Behavior: Updates the Metalis crane: starts, stops or follows the magnet
 *   when the crane stands still.
 * Evidence: It is the registered update callback of the class Level04Crane
 *   (config/levels/class_callbacks.tsv). It calls func_1946F8
 *   (UpdateTurningPlatformWithRider). Its case table has 6 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1941B0; one complete USA placement
 */

/* LEVEL_04.REL:0x1941B0 */
struct Moby {
    char pad00[0x45];
    unsigned char state;
};

struct Game {
    char pad000[0x334];
    struct Moby *carrier;
    char pad338[8];
    float speed;
};

extern struct Game D_0024F950;
extern int func_194970(struct Moby *moby);
extern void func_194378(struct Moby *moby, unsigned char state);
extern void func_1946F8(struct Moby *moby);

static inline unsigned char IsStill(struct Game *game)
{
    if (!(__builtin_fabsf(game->speed) <= 0.1f)) {
        return 0;
    }
    return 1;
}

void func_1941B0(struct Moby *moby)
{
    struct Game *game = &D_0024F950;

    switch (moby->state) {
    case 0:
        if (func_194970(moby) == 0 && game->carrier == moby && IsStill(game)) {
            func_194378(moby, 3);
        }
        break;
    case 1:
        if (func_194970(moby) == 0 && game->carrier == moby && IsStill(game)) {
            func_194378(moby, 2);
        }
        break;
    case 2:
    case 3:
        if (func_194970(moby) == 0) {
            func_1946F8(moby);
        }
        break;
    case 4:
        if (IsStill(game) && game->carrier != moby) {
            moby->state = 0;
        }
        break;
    case 5:
        if (IsStill(game) && game->carrier != moby) {
            moby->state = 1;
        }
        break;
    }
}
