/* USA LEVEL_01.REL, [0x023150, 0x023834).
 * Alternative phase 0 transition with direct field accesses.
 * GNU EE trial -O2 -G0 links 1740 text bytes for a 1764-byte body. The first
 * difference is the early return branch displacement at +0x30. The
 * emitted 13-entry switch table first differs at index 1.
 *
 * Reopen with the original request and history-store lifetimes in phase 0.
 * The module-local helper and data bindings also need independent review.
 */
typedef struct PlayerGadget PlayerGadget;
typedef struct GadgetPart GadgetPart;
typedef struct Voice Voice;
typedef struct GadgetRecord GadgetRecord;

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
    unsigned long long flags;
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

extern GadgetHudRef D_001F3FAC;
extern LevelParts *D_00206D90;
extern float D_00217DC0[16];
extern SoundPreset *D_001F0F4C;
extern int func_023108(const PlayerState *player);
extern int func_07CE40(char *part);
extern int func_07CAB8(char *part, int mode);
extern char *func_024670(unsigned int gadget, int column);
extern GadgetPart *func_07C558(PartDefinition *definition, unsigned int variant_key,
                                  float *basis, int mask);
extern void func_07C670(GadgetPart *part, int notify);
extern void func_07C7D0(char *part);
extern void func_12A118(char *selection, unsigned int *bank, unsigned int bank_id);
extern unsigned char func_07C9E8(unsigned char *part);
extern void func_07CD28(GadgetPart *part, unsigned int index, float blend,
                                  int mode, int repeat, float weight);
extern void func_0809D0(GadgetPart *part, int sound, Voice **handle, int loop,
                               int c4, int b1, unsigned char priority, int b0,
                               float f0, float f1, float f2, float f3);
extern void func_03A358(char *player, unsigned short display_id);
extern void func_07CB58(GadgetPart *part, float blend, unsigned int index);
extern void func_03BE20(void *player);
extern char *func_0011D8(void);
extern GadgetRecord *func_024500(unsigned int gadget, int column);
extern int func_024628(int gadget, int column);
extern void func_0B7240(unsigned int index, unsigned int value);
extern void func_0B7258(unsigned int index, unsigned int value);
extern void func_0B7148(int index, int value);

void func_023150(PlayerGadget *player, float elapsed)
{
    GadgetInput *input = &player->input;
    GadgetPart *part;
    GadgetPart *new_part;
    GadgetChoice *choice;
    int restart_part;
    GadgetUpdate update;

    if (player->state == 33)
        return;
    if (player->flags & (1ULL << 60)) {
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
            ((player->gadget == 1 && !func_023108((const PlayerState *)player)) ||
             (player->flags & (1ULL << 43)))) {
            player->previous_gadget = player->next_gadget;
            player->next_gadget = player->queued_gadget;
            player->queued_gadget = 0;
            break;
        }
        if (player->block_request) {
            player->queued_gadget = 0;
            break;
        }
        queued = player->queued_gadget;
        player->queued_gadget = 0;
        if (queued != 0 && queued != player->gadget) {
            player->requested_gadget = queued;
        } else if (!(player->flags & (1ULL << 43))) {
            if (input->buttons_pressed & (D_001F3FAC.hud->mode == 2 ? 0x2200 : 0x2000)) {
                if (player->gadget == 1 && player->part != 0 &&
                    func_023108((const PlayerState *)player) &&
                    func_07CE40((char *)player->part) == 0) {
                    player->requested_gadget = player->next_gadget;
                }
            } else if ((input->buttons_pressed & 0x8000) && player->gadget != 1) {
                player->requested_gadget = 1;
            }
        }

        if (player->requested_gadget != 0) {
            int selected;

            player->phase = 2;
            if (player->requested_gadget == 14 || player->gadget == 14) {
                player->gadget = player->requested_gadget;
                player->requested_gadget = 0;
                player->initialized = 0;
                break;
            }
            if (!player->inhibit_9B4 && !player->inhibit_9B8 &&
                player->gadget != 1 && player->requested_gadget != 1 &&
                player->requested_gadget != 20 && player->requested_gadget != 7) {
                player->previous_gadget = player->gadget;
                player->next_gadget = player->requested_gadget;
            } else if (player->gadget == 1 && player->next_gadget != player->requested_gadget &&
                       player->requested_gadget != player->gadget) {
                player->previous_gadget = player->next_gadget;
                player->next_gadget = player->requested_gadget;
            }

            selected = player->requested_gadget;
            player->requested_gadget = 0;
            player->gadget = selected;
            player->initialized = 0;
            D_001F3FAC.hud->gadget = selected;
            D_001F3FAC.hud->next_gadget = player->next_gadget;
            D_001F3FAC.hud->previous_gadget = player->previous_gadget;
        }
        break;
    }

    case 1:
        if (func_07CAB8((char *)player->part, 0))
            player->phase = 2;
        break;

    case 2: {
        PartDefinition *definition = 0;
        LevelParts *parts;
        PartDefinition *entry;
        unsigned int class_key;
        unsigned int variant_key;
        unsigned int i;

        choice = (GadgetChoice *)func_024670(player->gadget, player->gadget_column);
        if (choice == 0)
            break;
        player->counter_99C = 0;
        player->counter_998 = 0;
        class_key = choice->class_key;
        variant_key = choice->variant_key;
        parts = D_00206D90;
        if (parts->count != 0) {
            entry = parts->definitions;
            for (i = 0; i < parts->count; i++, entry++) {
                if (entry->key == class_key) {
                    definition = entry;
                    break;
                }
            }
        }
        new_part = definition != 0
            ? func_07C558(definition, variant_key, D_00217DC0, 255) : 0;
        if (new_part == 0) {
            player->gadget = player->gadget_snapshot;
            D_001F3FAC.hud->gadget = player->gadget;
            restart_part = 1;
            break;
        }
        if (player->gadget == 7) {
            *new_part->owner_slot = player;
            player->gadget = player->gadget_snapshot;
            D_001F3FAC.hud->gadget = player->gadget;
            restart_part = 1;
            break;
        }
        part = player->part;
        if (part != 0) {
            func_07C670(part, 1);
            if (part->flags & 6)
                func_07C7D0((char *)part);
        }
        player->part = new_part;
        if (player->part != 0) {
            PartVariant *variant = &new_part->class->variants[new_part->variant];

            if (variant->bank_id != 255 && variant->bank_signatures != 0)
                func_12A118((char *)player, variant->bank_signatures - 2, variant->bank_id);
        }
        new_part->flags |= 0x10;
        player->transition_time = choice->transition_time;
        player->transition_kind = choice->transition_kind;

        if (player->gadget != 1 && player->part != 0 &&
            func_07C9E8((unsigned char *)player->part) >= 2) {
            player->phase = 3;
            func_07CD28(player->part, 1, 0.1f, 0, 1, 0.0f);
            player->part->animation_mode = 3;
            if (D_001F0F4C != 0) {
                SoundPreset *sound = D_001F0F4C;

                func_0809D0(player->part, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->settings[0], sound->settings[1],
                             sound->settings[2], sound->settings[3]);
            }
        } else {
            restart_part = 1;
        }
        *new_part->owner_slot = player;
        if (player->part != 0)
            func_03A358((char *)player, player->part->display_id);
        break;
    }

    case 3:
        if ((player->part != 0 && func_07CAB8((char *)player->part, 0)) ||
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

    if (restart_part && player->part != 0) {
        player->phase = 0;
        player->initialized = 1;
        player->part->animation_mode = 0;
        func_07CB58(player->part, 0.0f, 0);
    }

    part = player->part;
    if (part != 0 && !(part->flags & 0x20) && part->class != 0 &&
        part->class->update != 0 && player->initialized) {
        part->class->update(part, elapsed);
        if (part->class->behavior->update_player != 0) {
            func_03BE20(player);
            update.context = func_0011D8();
            update.player = player;
            update.player_index = 0;
            part->class->behavior->update_player(part, &update, elapsed);
        }
    }

    if (func_024500(player->gadget, -1) != 0) {
        const WeaponValues *values = (const WeaponValues *)func_024628(player->gadget, player->gadget_column);

        choice = (GadgetChoice *)func_024670(player->gadget, player->gadget_column);
        if (values != 0 && choice != 0) {
            func_0B7240(0, values->hud_value);
            func_0B7258(0, choice->hud_value);
            func_0B7148(0, 90);
        }
    } else {
        func_0B7258(0, 0);
        func_0B7148(0, 90);
    }
    player->block_request = 0;
}
