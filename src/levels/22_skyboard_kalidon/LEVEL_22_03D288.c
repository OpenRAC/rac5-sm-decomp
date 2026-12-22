/* RAC5 role
 * Symbol: func_03D288
 * Name: ChoosePlayerStateFromPad
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Reads the pressed and held pad buttons of the player and writes
 *   the next state number. The button masks depend on the control layout
 *   setting. It handles the main action button, a second held button, the
 *   start of the idle state, a gadget sound, and the follow-up moves for the
 *   current gadget kind and move index, and it removes the used button bits
 *   from the held word.
 * Evidence: func_01EA78 and func_01EAB0 give the gadget kind and move that
 *   select the state numbers, func_0733A8 plays the positional sound, and
 *   func_079480 is called only for the player object D_00186D40. The names of
 *   the states and the unit of the stick value are not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x03D288; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x03D288 */
typedef struct {
    char pad00[0x14];
    unsigned int pressed;
    unsigned int held;
    char pad1C[4];
    float stick_y;
} Pad;

typedef struct {
    char pad00[0x45];
    unsigned char move;
} Gadget;

typedef struct {
    char pad00[0x24];
    int layout;
} Settings;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad000[0xC0];
    Pad pad;
    char padE4[0x102 - 0xE4];
    short next_state;
    char pad104[0x2C0 - 0x104];
    int field_2C0;
    char pad2C4[0x5A4 - 0x2C4];
    Gadget *gadget;
    char pad5A8[0x960 - 0x5A8];
    unsigned long flags;
    char pad968[0x9A0 - 0x968];
    int gadget_id;
    char pad9A4[0x9CD - 0x9A4];
    unsigned char gadget_ready;
    char pad9CE;
    unsigned char field_9CF;
} Player;

typedef struct {
    unsigned char on;
} Flag;

extern Settings *D_0015332C;
extern Sound *D_00153994;
extern Player D_00186D40;

extern int func_0604D8(Player *player, unsigned int *buttons);
extern void *func_0463F0(Player *player);
extern void func_079480(int mask, int value);
extern int func_043BA0(Player *player);
extern void func_01EAD0(Player *player, int value);
extern int func_01FEC8(int value, int table);
extern int func_01EC08(Player *player);
extern void func_0733A8(Gadget *object, Sound *sound, float volume, float pitch, float near_distance, float far_distance,
                        void **handle, int loop, int c4, int b1, unsigned char priority, int b0);
extern int func_01EA78(Player *player);
extern unsigned char func_01EAB0(Player *player);
extern int func_12AAC0(Gadget *gadget);

static __inline__ Flag IsGadgetReady(Player *player)
{
    Flag ready;

    ready.on = 0;
    if (player->gadget_ready)
        ready.on = player->gadget_id != 1;
    return ready;
}

static __inline__ Flag CanAim(Player *player)
{
    Flag ready;

    ready.on = 0;
    if (!((int)(player->flags >> 58) & 1))
        ready.on = player->gadget_id != 1;
    return ready;
}

static __inline__ void ResetMove(Player *player)
{
    Gadget *gadget = player->gadget;

    if (gadget != 0 && gadget->move >= 4 && gadget->move < 0xFE)
        gadget->move = 0;
}

static __inline__ void StartMove(Player *player, int state)
{
    player->next_state = state;
    ResetMove(player);
}

static __inline__ void PlaySound(Gadget *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0)
{
    if (sound != 0)
        func_0733A8(object, sound, sound->volume, sound->pitch, sound->near_distance, sound->far_distance, handle, loop, c4, b1, priority, b0);
}

void func_03D288(Player *player, int primary, int secondary)
{
    Pad *pad;
    unsigned int buttons;
    unsigned int button;
    unsigned int held;
    unsigned int pressed;
    int kind;
    int move;
    int swapped_layout;

    pad = &player->pad;
    if (pad == 0)
        return;
    buttons = pad->pressed;
    if (func_0604D8(player, &buttons))
        player->next_state = 0x23;
    swapped_layout = 2;
    held = pad->held;
    if (D_0015332C->layout == swapped_layout ? held & 0x4100 : held & 0x4000) {
        if (func_0463F0(player)) {
            player->next_state = 0x19;
            return;
        }
        if (((int)(player->flags >> 52) & 1) && ((pad->pressed & 0x40) || pad->stick_y < -0.4f) && CanAim(player).on) {
            player->field_2C0 = 0;
            player->next_state = 0x35;
        } else {
            player->next_state = 3;
        }
        held = pad->held;
        if (D_0015332C->layout == 2)
            held &= ~0x4100;
        else
            held &= ~0x4000;
        pad->held = held;
        if (player == &D_00186D40)
            func_079480(2, held);
        return;
    }
    if (held & 0x8000) {
        if (!(player->flags & 0x1000080000000000)) {
            if (func_043BA0(player)) {
                player->next_state = 0x16;
                return;
            }
            if (!(player->flags & 0x200000000000000)) {
                func_01EAD0(player, 1);
                player->next_state = 9;
                return;
            }
        }
    }
    if (player->next_state == -1) {
        if (D_0015332C->layout == 2)
            button = buttons & 0x800;
        else
            button = buttons & 0x200;
        if (D_0015332C->layout == 2 ? button == 0x800 : button == 0x200) {
            if (!(player->flags & 0x100000000000000)) {
                player->next_state = 1;
                return;
            }
        }
    }
    if (D_00153994 != 0 && player->gadget != 0) {
        held = pad->held;
        if (D_0015332C->layout == 2 ? held & 0x2200 : held & 0x2000) {
            if (func_01FEC8(player->gadget_id, -1) && !func_01EC08(player))
                PlaySound(player->gadget, D_00153994, 0, 0, 0, 0, 0, 1);
        }
    }
    if (primary && player->gadget != 0 && IsGadgetReady(player).on) {
        kind = func_01EA78(player);
        move = func_01EAB0(player);
        if (kind == 2 && move == 4)
            StartMove(player, 0x17);
        if (kind == 3) {
            if (move == 8)
                StartMove(player, 0x38);
            else if (move == 9)
                StartMove(player, 0x3E);
        }
        if (kind == 4 && move == 5)
            StartMove(player, 0x1E);
        if (kind == 5 && (move == 6 || move == 4))
            StartMove(player, 0x45);
        if (kind == 8 && move == 10)
            player->next_state = 0x3D;
        if (kind == 7) {
            pressed = pad->pressed;
            if (D_0015332C->layout == 2 ? pressed & 0x2200 : pressed & 0x2000) {
                if (player->gadget != 0 && func_12AAC0(player->gadget)) {
                    player->next_state = 0x25;
                    player->field_9CF = 1;
                }
            }
        }
    }
    if ((primary || secondary) && player->gadget != 0 && IsGadgetReady(player).on) {
        if (func_01EA78(player) == 6 && func_01EAB0(player) == 11)
            player->next_state = 0x48;
    }
}
