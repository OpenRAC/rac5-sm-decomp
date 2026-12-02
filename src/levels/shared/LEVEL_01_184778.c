/* LEVEL_01.REL:0x184778
 * 92-byte predicate with a 53-entry switch. State 31 tests the halfword at
 * +0x108.
 */
typedef struct {
    unsigned char unknown_000[0x100];
    short state;
    unsigned char unknown_102[6];
    unsigned short substate;
} PlayerState;

int func_184778(const void *context, const PlayerState *player)
{
    switch (player->state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 35:
    case 52:
        return 1;
    case 31:
        switch (player->substate) {
        case 0:
        case 1:
        case 9:
            return 1;
        default:
            return 0;
        }
    default:
        return 0;
    }
}
