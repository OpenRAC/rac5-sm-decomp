/* RAC5 role
 * Symbol: func_19B690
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
 *   scene ends. The string at D_001F7250 is mt_find_titanium_bolt,
 *   MEMCARD_SetDanSkinUnlocked is a named import, func_026118 compares two
 *   counts for ten locations and func_124A18 starts a save operation. The
 *   meaning of the value 0x292 is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x19B690; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x19B690 */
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
extern Player D_002025C0;
extern int D_001ED970;
extern const char D_001F7250[];
extern void *D_001DC268;
extern unsigned int D_001C73B8;
extern int func_031F68(char *object);
extern void func_001138(int index);
extern void func_026178(unsigned int location, int base);
extern int func_026118(void);
extern void MEMCARD_SetDanSkinUnlocked__FUi(unsigned int unlocked);
extern void func_0AFD00(const char *name, int value);
extern void func_073A88(struct O07C670 *object, int notify);
extern int func_124A18(int location);
extern void func_021EF0(struct Rec *player, int mode);
extern void func_074950(float value);
extern int SND_PlayPositionalSound(void *sound, const float *position, float delay, void **handle, unsigned int group)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_19B690(Pickup *pickup)
{
    Settings *settings = pickup->settings;
    State *data = pickup->data;
    Player *player = &D_002025C0;

    if ((unsigned char)func_031F68((char *)player) == 0 && settings->mode.any == 0)
        func_001138(0);
    func_026178(data->location, settings->base);
    if (func_026118()) {
        pickup->state = 2;
        MEMCARD_SetDanSkinUnlocked__FUi(1);
    } else {
        func_0AFD00(D_001F7250, 0x292);
        func_073A88((struct O07C670 *)pickup, 1);
    }
    func_124A18(D_001ED970);
    if (!func_031F68((char *)player) && settings->mode.flag.keep_control == 0) {
        player->state = settings->mode.flag.restore_state != 0 ? 31 : 0;
        func_021EF0((struct Rec *)player, 1);
        func_074950(1.0f);
        player->model->skeleton->link = data->link;
    }
    if (settings->mode.flag.keep_control != 0 && D_001ED970 == 3 && D_001DC268 != 0)
        SND_PlayPositionalSound(D_001DC268, pickup->position, 0.0f, 0, D_001C73B8);
}
