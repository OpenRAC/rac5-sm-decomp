/* RAC5 role
 * Symbol: func_020450
 * Name: UpdateWeaponChange
 * Kind: descriptive
 * Subsystem: Player / Weapon change
 * Confidence: high
 * Behavior: Runs one step of the weapon change of a player. Phase 0 takes a
 *   queued weapon or a button press as the next request and shifts the
 *   current, next and previous weapon numbers, which it also copies to the
 *   display record. Phase 1 waits for the old object to finish, phase 2
 *   creates the object of the new weapon and starts its draw animation and
 *   sound, and phase 3 waits for that animation. After that it updates the
 *   held object and writes the ammunition and capacity of the weapon to the
 *   display. It does nothing in player state 33 and only marks the held object
 *   while the disabling flag is set.
 * Evidence: func_021A90 returns the weapon record with the class and variant
 *   key, and func_06FE68 creates the object from the definition with that key
 *   in D_001A7EA0. func_0703D8 starts an animation, func_073C48 plays the
 *   sound in D_0018FFEC, and func_0A57A0, func_0A57D8 and func_0A56A8 set the
 *   display values of a player. The names of the single weapon numbers are not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x020450; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x020450 */
typedef struct PlayerGadget PlayerGadget;
typedef struct GadgetPart GadgetPart;
typedef struct Voice Voice;
typedef struct Cell Cell;

typedef struct {
    unsigned short pad_00[0x100 / 2];
    short state;
} PlayerState;

typedef struct {
    PlayerGadget *player;
    char *context;
    int player_index;
} GadgetUpdate;

typedef struct {
    char pad_00[0x60];
    void (*update_player)(GadgetPart *, GadgetUpdate *, float);
} PartBehavior;

typedef struct {
    char pad_00[0x1C];
    unsigned int *bank_signatures;
    char pad_20[0x11];
    unsigned char bank_id;
    char pad_32[2];
} PartVariant;

typedef struct {
    char pad_00[4];
    PartVariant *variants;
    char pad_08[8];
    PartBehavior *behavior;
    char pad_14[8];
    void (*update)(GadgetPart *, float);
} PartClass;

struct GadgetPart {
    char pad_00[0x40];
    PartClass *class;
    unsigned char variant;
    unsigned char animation_mode;
    char pad_46[0x58 - 0x46];
    PlayerGadget **owner_slot;
    char pad_5C[8];
    int flags;
    char pad_68[0x74 - 0x68];
    unsigned short display_id;
};

typedef struct {
    char pad_00[0x18];
    unsigned int buttons_pressed;
} GadgetInput;

struct PlayerGadget {
    char pad_00[0xC0];
    GadgetInput input;
    char pad_DC[0xF4 - 0xDC];
    int player_number;
    int gadget_column;
    char pad_FC[4];
    short state;
    char pad_102[0x5A4 - 0x102];
    GadgetPart *part;
    char pad_5A8[0x960 - 0x5A8];
    unsigned long flags;
    char pad_968[0x998 - 0x968];
    int counter_998;
    int counter_99C;
    int gadget;
    int requested_gadget;
    int next_gadget;
    int previous_gadget;
    char pad_9B0[4];
    int inhibit_9B4;
    int inhibit_9B8;
    int gadget_snapshot;
    int queued_gadget;
    int phase;
    float transition_time;
    unsigned char transition_kind;
    unsigned char initialized;
    unsigned char pad_9CE;
    unsigned char block_request;
};

typedef struct {
    char pad_00[0x24];
    int mode;
    char pad_28[0x13720 - 0x28];
    int gadget;
    int next_gadget;
    int previous_gadget;
} GadgetHud;

typedef struct {
    GadgetHud *hud;
} GadgetHudRef;

typedef struct {
    unsigned int class_key;
    unsigned int variant_key;
    float transition_time;
    unsigned char transition_kind;
    char pad_0D[0x38 - 0x0D];
    unsigned int hud_value;
} GadgetChoice;

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x44 - 0x28];
} PartDefinition;

typedef struct {
    char pad_00[0x34];
    PartDefinition *definitions;
    unsigned int count;
} LevelParts;

typedef struct {
    char pad_00[0x14];
    float settings[4];
} SoundPreset;

typedef struct {
    char pad_00[0x40];
    unsigned int hud_value;
} WeaponValues;

extern GadgetHudRef D_001950B4;
extern struct {
    LevelParts *parts;
} D_001A7EA0;
extern float D_001C0100[16];
extern SoundPreset *D_0018FFEC;
extern int func_020408(const PlayerState *player);
extern int func_0704F0(char *part);
extern int func_070188(GadgetPart *part, int mode);
extern int func_021A90(unsigned int gadget, int column);
extern GadgetPart *func_06FE68(PartDefinition *definition, unsigned int variant_key,
                                  float *basis, int mask);
extern void func_06FF78(GadgetPart *part, int mode);
extern void func_070058(char *part);
extern void func_1064C0(char *selection, unsigned int *bank, unsigned int bank_id);
extern unsigned char func_0700B8(unsigned char *part);
extern void func_0703D8(GadgetPart *part, unsigned int index, float blend,
                                  int mode, int repeat, float weight);
extern void func_073C48(GadgetPart *part, int sound, Voice **handle, int loop,
                               int c4, int b1, unsigned char priority, int b0,
                               float f0, float f1, float f2, float f3);
extern void func_035DC0(char *player, unsigned short display_id);
extern void func_070208(GadgetPart *part, float blend, unsigned int index);
extern void func_037618(void *player);
extern char *func_000DD0(void);
extern void *func_0218D0(unsigned int gadget, int column);
extern Cell *func_021A48(unsigned int gadget, int column);
extern void func_0A57A0(unsigned int index, unsigned int value);
extern void func_0A57D8(unsigned int index, unsigned int value);
extern void func_0A56A8(int index, int value);

static inline int TakeQueued(PlayerGadget *player)
{
    int queued = player->queued_gadget;

    player->queued_gadget = 0;
    return queued;
}

static inline PartDefinition *FindDefinition(LevelParts *parts, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < parts->count; i++) {
        if (parts->definitions[i].key == key)
            return &parts->definitions[i];
    }
    return 0;
}

static inline GadgetPart *CreatePart(unsigned int class_key, unsigned int variant_key, float *basis, int mask)
{
    PartDefinition *definition = FindDefinition(D_001A7EA0.parts, class_key);

    if (definition == 0)
        return 0;
    return func_06FE68(definition, variant_key, basis, mask);
}

static inline void UpdatePart(PlayerGadget *player, int restart, float elapsed)
{
    GadgetPart *part;

    if (restart) {
        if (player->part == 0)
            return;
        player->phase = 0;
        player->initialized = 1;
        player->part->animation_mode = 0;
        func_070208(player->part, 0.0f, 0);
    }
    part = player->part;
    if (part != 0 && !(part->flags & 0x20) && part->class != 0 && part->class->update != 0 && player->initialized) {
        part->class->update(part, elapsed);
        if (part->class->behavior->update_player != 0) {
            GadgetUpdate update;

            func_037618(player);
            update.context = func_000DD0();
            update.player = player;
            update.player_index = player->player_number - 1;
            part->class->behavior->update_player(part, &update, elapsed);
        }
    }
}

void func_020450(PlayerGadget *player, float elapsed)
{
    GadgetInput *input = &player->input;
    GadgetPart *part;
    GadgetPart *new_part;
    GadgetChoice *choice;
    int restart_part;

    if (player->state == 33)
        return;
    if (player->flags & (1UL << 60)) {
        if (player->part != 0)
            player->part->flags |= 0x20;
        return;
    }
    if (player->part != 0)
        player->part->flags &= ~0x20;
    if (player->initialized)
        player->gadget_snapshot = player->gadget;

    restart_part = 0;
    switch (player->phase) {
    case 0: {
        int queued;

        if (player->queued_gadget != 0 &&
            ((player->gadget == 1 && !func_020408((const PlayerState *)player)) ||
             (player->flags & (1UL << 43)))) {
            player->previous_gadget = player->next_gadget;
            player->next_gadget = player->queued_gadget;
            player->queued_gadget = 0;
            break;
        }
        if (player->block_request) {
            player->queued_gadget = 0;
            break;
        }
        queued = TakeQueued(player);
        if (queued != 0 && queued != player->gadget && queued != 0) {
            player->requested_gadget = queued;
        } else if (!(player->flags & (1UL << 43))) {
            if (input->buttons_pressed & (D_001950B4.hud->mode == 2 ? 0x2200 : 0x2000)) {
                if (player->gadget == 1 && player->part != 0 &&
                    func_020408((const PlayerState *)player) &&
                    func_0704F0((char *)player->part) == 0) {
                    player->requested_gadget = player->next_gadget;
                }
            } else if ((input->buttons_pressed & 0x8000) && player->gadget != 1) {
                player->requested_gadget = 1;
            }
        }

        if (player->requested_gadget != 0) {
            player->phase = 2;
            if (player->requested_gadget == 14 || player->gadget == 14) {
                player->gadget = player->requested_gadget;
                player->requested_gadget = 0;
                player->initialized = 0;
                break;
            }
            if (!player->inhibit_9B4 && !player->inhibit_9B8 && player->gadget != 1 &&
                player->requested_gadget != 1 && player->requested_gadget != 20 && player->requested_gadget != 7) {
                player->previous_gadget = player->gadget;
                player->next_gadget = player->requested_gadget;
            } else if (player->gadget == 1 && player->next_gadget != player->requested_gadget && player->requested_gadget != player->gadget) {
                player->previous_gadget = player->next_gadget;
                player->next_gadget = player->requested_gadget;
            }
            player->gadget = player->requested_gadget;
            player->requested_gadget = 0;
            player->initialized = 0;
            D_001950B4.hud->gadget = player->gadget;
            D_001950B4.hud->next_gadget = player->next_gadget;
            D_001950B4.hud->previous_gadget = player->previous_gadget;
        }
        break;
    }

    case 1:
        if (func_070188(player->part, 0))
            player->phase = 2;
        break;

    case 2: {
        choice = (GadgetChoice *)func_021A90(player->gadget, player->gadget_column);
        if (choice == 0)
            break;
        player->counter_99C = 0;
        player->counter_998 = 0;
        new_part = CreatePart(choice->class_key, choice->variant_key, D_001C0100, 255);
        if (new_part == 0) {
            player->gadget = player->gadget_snapshot;
            D_001950B4.hud->gadget = player->gadget;
            restart_part = 1;
            break;
        }
        if (player->gadget == 7) {
            *new_part->owner_slot = player;
            player->gadget = player->gadget_snapshot;
            D_001950B4.hud->gadget = player->gadget;
            restart_part = 1;
            break;
        }
        part = player->part;
        if (part != 0) {
            func_06FF78(part, 1);
            if (part->flags & 6)
                func_070058((char *)part);
        }
        player->part = new_part;
        if (player->part != 0) {
            PartVariant *variant = &new_part->class->variants[new_part->variant];

            if (variant->bank_id < 255 && variant->bank_signatures != 0)
                func_1064C0((char *)player, variant->bank_signatures - 2, variant->bank_id);
        }
        new_part->flags |= 0x10;
        player->transition_time = choice->transition_time;
        player->transition_kind = choice->transition_kind;

        if (player->gadget != 1 &&
            !(player->gadget == 16 && player->inhibit_9B4) && player->part != 0 &&
            func_0700B8((unsigned char *)player->part) >= 2) {
            player->phase = 3;
            func_0703D8(player->part, 1, 0.1f, 0, 1, 0.0f);
            player->part->animation_mode = 3;
            if (D_0018FFEC != 0) {
                SoundPreset *sound = D_0018FFEC;

                func_073C48(player->part, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->settings[0], sound->settings[1],
                             sound->settings[2], sound->settings[3]);
            }
        } else {
            restart_part = 1;
        }
        *new_part->owner_slot = player;
        if (player->part != 0)
            func_035DC0((char *)player, player->part->display_id);
        break;
    }

    case 3:
        if ((player->part != 0 && func_070188(player->part, 0)) ||
            player->queued_gadget == 1)
            restart_part = 1;
        break;

    /* These phases take the same follow-up path as the default. */
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        break;
    }

    UpdatePart(player, restart_part, elapsed);
    if (func_0218D0(player->gadget, -1) != 0) {
        const WeaponValues *values = (const WeaponValues *)func_021A48(player->gadget, player->gadget_column);

        const GadgetChoice *shown = (const GadgetChoice *)func_021A90(player->gadget, player->gadget_column);

        if (values != 0 && shown != 0) {
            func_0A57A0(player->player_number - 1, values->hud_value);
            func_0A57D8(player->player_number - 1, shown->hud_value);
            func_0A56A8(player->player_number - 1, 90);
        }
    } else {
        func_0A57D8(player->player_number - 1, 0);
        func_0A56A8(player->player_number - 1, 90);
    }
    player->block_request = 0;
}
