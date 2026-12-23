/* RAC5 role
 * Symbol: func_1F6490
 * Name: CollectTitaniumBolt
 * Kind: descriptive
 * Subsystem: Pickups / Titanium bolt
 * Confidence: high
 * Behavior: Finishes the pickup of a titanium bolt. Marks the bolt of this
 *   location as collected, unlocks the Dan skin when every location is
 *   complete and otherwise records the event name and destroys the pickup, and
 *   starts a save. Unless the settings keep control, it restores the player
 *   state, its idle mode and its skeleton link, and in level 3 it plays a
 *   sound at the pickup.
 * Evidence: The TitaniumBolt update callback calls this body when the pickup
 *   scene ends. The string at D_00277330 is mt_find_titanium_bolt,
 *   MEMCARD_SetDanSkinUnlocked is a named import, func_028A10 compares two
 *   counts for ten locations and func_1447D8 starts a save operation. The
 *   meaning of the value 0x292 is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F6490; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1F6490 */
typedef struct Settings {
    char pad_00[0x14];
    union {
        unsigned short any;
        struct {
            unsigned char restore_state;
            unsigned char keep_control;
        } flag;
    } mode;
    char pad_16[6];
    unsigned char base;
} Settings;

typedef struct State {
    char pad_00[0x90];
    unsigned int location;
    int link;
} State;

typedef struct Pickup {
    char pad_00[0x30];
    float position[3];
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *data;
} Pickup;

typedef struct Skeleton {
    char pad_00[0xDC];
    int link;
} Skeleton;

typedef struct Model {
    char pad_00[0x48];
    Skeleton *skeleton;
} Model;

typedef struct Player {
    char pad_000[0x100];
    short state;
    char pad_102[0x49A];
    Model *model;
} Player;

struct O07C670;
struct Rec;
extern Player D_002843D0;
extern int D_00264470;
extern const char D_00277330[];
extern void *D_00252770;
extern unsigned int D_0023CB38;
extern int func_03DB08(char *object);
extern void func_001138(int index);
extern void func_028A70(unsigned int location, int base);
extern int func_028A10(void);
extern void MEMCARD_SetDanSkinUnlocked__FUi(unsigned int unlocked);
extern void func_0C3E58(const char *name, int value);
extern void func_0845F8(struct O07C670 *object, int notify);
extern int func_1447D8(int location);
extern void func_024460(struct Rec *player, int mode);
extern void func_0854C0(float value);
extern int SND_PlayPositionalSound(void *sound, const float *position, float delay, void **handle, unsigned int group)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1F6490(Pickup *pickup)
{
    Settings *settings = pickup->settings;
    State *data = pickup->data;
    Player *player = &D_002843D0;

    if ((unsigned char)func_03DB08((char *)player) == 0 && settings->mode.any == 0)
        func_001138(0);
    func_028A70(data->location, settings->base);
    if (func_028A10()) {
        pickup->state = 2;
        MEMCARD_SetDanSkinUnlocked__FUi(1);
    } else {
        func_0C3E58(D_00277330, 0x292);
        func_0845F8((struct O07C670 *)pickup, 1);
    }
    func_1447D8(D_00264470);
    if (!func_03DB08((char *)player) && settings->mode.flag.keep_control == 0) {
        player->state = settings->mode.flag.restore_state != 0 ? 31 : 0;
        func_024460((struct Rec *)player, 1);
        func_0854C0(1.0f);
        player->model->skeleton->link = data->link;
    }
    if (settings->mode.flag.keep_control != 0 && D_00264470 == 3 && D_00252770 != 0)
        SND_PlayPositionalSound(D_00252770, pickup->position, 0.0f, 0, D_0023CB38);
}
