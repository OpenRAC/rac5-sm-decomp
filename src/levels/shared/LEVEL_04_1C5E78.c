/* LEVEL_04.REL:0x1C5E78
 * 60-byte predicate with a 32-entry switch. Out-of-range states return true.
 */
typedef struct {
    unsigned char unknown[0x45];
    unsigned char state;
} ActorState;

int func_1C5E78(const ActorState *actor)
{
    switch (actor->state) {
    case 1:
    case 6:
    case 10:
    case 11:
    case 12:
    case 13:
    case 18:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 29:
    case 30:
    case 31:
    case 32:
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
    case 20:
    case 21:
    case 28:
    default:
        return 1;
    }
}
