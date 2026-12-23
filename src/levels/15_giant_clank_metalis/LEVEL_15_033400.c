/* RAC5 role
 * Symbol: func_033400
 * Name: SetPlayerActionFlags
 * Kind: descriptive
 * Subsystem: Player / Update
 * Confidence: medium
 * Behavior: Sets or clears single bits in two 64-bit flag words of the
 *   player, chosen by the player's current action number. For several actions
 *   it also calls a helper that marks a byte of the player when the player
 *   state is not 1. Actions without an entry change nothing.
 * Evidence: UpdatePlayer at LEVEL_01:0x037A60 calls it once per pass between
 *   the input and movement steps. The action is the halfword at 0x100, the
 *   flag words lie at 0x960 and 0x968, and func_0333D0 reaches func_05BFF0,
 *   which writes the byte at 0x391. What each bit allows or forbids is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x033400, LEVEL_21.REL + 0x033400; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x033400 */
typedef struct {
    unsigned long low : 32;
    unsigned long bit_32 : 1;
    unsigned long bit_33 : 1;
    unsigned long mid_34 : 3;
    unsigned long bit_37 : 1;
    unsigned long bit_38 : 1;
    unsigned long bit_39 : 1;
    unsigned long mid_40 : 4;
    unsigned long bit_44 : 1;
    unsigned long mid_45 : 3;
    unsigned long bit_48 : 1;
    unsigned long mid_49 : 5;
    unsigned long bit_54 : 1;
    unsigned long high : 9;
} ActionFlags;

typedef struct {
    unsigned long low : 4;
    unsigned long bit_4 : 1;
    unsigned long mid_5 : 1;
    unsigned long bit_6 : 1;
    unsigned long high : 57;
} ExtraFlags;

typedef struct {
    char pad_000[0x100];
    short action;
    char pad_102[0x85E];
    ActionFlags flags;
    ExtraFlags extra;
    char pad_970[0x30];
    int state;
} Player;

extern void func_05BFF0(Player *player);
extern void func_0333D0(Player *player);

void func_033400(Player *player)
{
    switch (player->action) {
    case 0:
        player->flags.bit_32 = 1;
        player->flags.bit_37 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->flags.bit_48 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        if (player->state != 1)
            func_05BFF0(player);
        break;
    case 23:
        player->flags.bit_32 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 62:
        player->flags.bit_37 = 1;
        func_0333D0(player);
        /* fall through */
    case 56:
        player->flags.bit_32 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 30:
        player->flags.bit_32 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 69:
        player->flags.bit_32 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 72:
        player->flags.bit_32 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 0;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 1:
        player->flags.bit_37 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_48 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        func_0333D0(player);
        break;
    case 2:
    case 52:
        player->flags.bit_39 = 1;
        player->flags.bit_37 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        player->flags.bit_48 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        func_0333D0(player);
        break;
    case 15:
        player->flags.bit_37 = 1;
        player->flags.bit_38 = 1;
        player->extra.bit_4 = 1;
        func_0333D0(player);
        break;
    case 3:
    case 53:
    case 71:
        player->flags.bit_54 = 1;
        player->flags.bit_37 = 1;
        player->flags.bit_44 = 1;
        func_0333D0(player);
        break;
    case 4:
    case 54:
    case 64:
        player->flags.bit_54 = 1;
        player->flags.bit_44 = 1;
        player->flags.bit_37 = 1;
        player->flags.bit_38 = 1;
        func_0333D0(player);
        break;
    case 5:
        player->flags.bit_44 = 1;
        player->flags.bit_39 = 1;
        player->flags.bit_37 = 1;
        player->flags.bit_33 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        func_0333D0(player);
        break;
    case 58:
        player->flags.bit_54 = 1;
        player->flags.bit_44 = 1;
        player->flags.bit_37 = 1;
        break;
    case 6:
        player->flags.bit_54 = 1;
        player->flags.bit_44 = 1;
        player->flags.bit_37 = 1;
        func_0333D0(player);
        break;
    case 14:
        player->flags.bit_54 = 1;
        player->flags.bit_38 = 1;
        player->extra.bit_4 = 1;
        break;
    case 7:
    case 8:
    case 16:
    case 17:
    case 18:
    case 29:
    case 63:
        player->flags.bit_54 = 1;
        break;
    case 9:
    case 10:
    case 11:
    case 36:
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->extra.bit_4 = 1;
        player->extra.bit_6 = 1;
        break;
    case 20:
        player->flags.bit_33 = 1;
        player->flags.bit_32 = 1;
        player->extra.bit_4 = 1;
        break;
    case 61:
        player->flags.bit_32 = 0;
        player->flags.bit_39 = 1;
        player->flags.bit_33 = 1;
        player->flags.bit_44 = 1;
        break;
    case 19:
    case 22:
    case 38:
    case 42:
    case 49:
    case 66:
    case 67:
    case 68:
    case 70:
        player->flags.bit_33 = 1;
        break;
    case 50:
        player->flags.bit_33 = 0;
        break;
    case 33:
        player->extra.bit_6 = 1;
        break;
    }
}
