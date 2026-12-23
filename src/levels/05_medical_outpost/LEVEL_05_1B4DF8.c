/* RAC5 role
 * Symbol: func_1B4DF8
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
 *   scene ends. The string at D_002156A0 is mt_find_titanium_bolt,
 *   MEMCARD_SetDanSkinUnlocked is a named import, func_027200 compares two
 *   counts for ten locations and func_12EC18 starts a save operation. The
 *   meaning of the value 0x292 is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1B4DF8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1B4DF8 */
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
extern Player D_00220E40;
extern int D_002096F0;
extern const char D_002156A0[];
extern void *D_001F7F00;
extern unsigned int D_001E3338;
extern int func_036748(char *object);
extern void func_001138(int index);
extern void func_027260(unsigned int location, int base);
extern int func_027200(void);
extern void MEMCARD_SetDanSkinUnlocked__FUi(unsigned int unlocked);
extern void func_0B7510(const char *name, int value);
extern void func_079CF8(struct O07C670 *object, int notify);
extern int func_12EC18(int location);
extern void func_022CE0(struct Rec *player, int mode);
extern void func_07ABF0(float value);
extern int SND_PlayPositionalSound(void *sound, const float *position, float delay, void **handle, unsigned int group)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1B4DF8(Pickup *pickup)
{
    Settings *settings = pickup->settings;
    State *data = pickup->data;
    Player *player = &D_00220E40;

    if ((unsigned char)func_036748((char *)player) == 0 && settings->mode.any == 0)
        func_001138(0);
    func_027260(data->location, settings->base);
    if (func_027200()) {
        pickup->state = 2;
        MEMCARD_SetDanSkinUnlocked__FUi(1);
    } else {
        func_0B7510(D_002156A0, 0x292);
        func_079CF8((struct O07C670 *)pickup, 1);
    }
    func_12EC18(D_002096F0);
    if (!func_036748((char *)player) && settings->mode.flag.keep_control == 0) {
        player->state = settings->mode.flag.restore_state != 0 ? 31 : 0;
        func_022CE0((struct Rec *)player, 1);
        func_07ABF0(1.0f);
        player->model->skeleton->link = data->link;
    }
    if (settings->mode.flag.keep_control != 0 && D_002096F0 == 3 && D_001F7F00 != 0)
        SND_PlayPositionalSound(D_001F7F00, pickup->position, 0.0f, 0, D_001E3338);
}
