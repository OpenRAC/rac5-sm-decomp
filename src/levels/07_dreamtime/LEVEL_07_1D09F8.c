/* RAC5 role
 * Symbol: func_1D09F8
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
 *   scene ends. The string at D_0023F070 is mt_find_titanium_bolt,
 *   MEMCARD_SetDanSkinUnlocked is a named import, func_028748 compares two
 *   counts for ten locations and func_1362A0 starts a save operation. The
 *   meaning of the value 0x292 is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1D09F8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1D09F8 */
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
extern Player D_0024AA40;
extern int D_0022F4F0;
extern const char D_0023F070[];
extern void *D_0021DB28;
extern unsigned int D_002082B8;
extern int func_038F68(char *object);
extern void func_001138(int index);
extern void func_0287A8(unsigned int location, int base);
extern int func_028748(void);
extern void MEMCARD_SetDanSkinUnlocked__FUi(unsigned int unlocked);
extern void func_0BAFC8(const char *name, int value);
extern void func_07E7F0(struct O07C670 *object, int notify);
extern int func_1362A0(int location);
extern void func_0241A8(struct Rec *player, int mode);
extern void func_07F6B8(float value);
extern int SND_PlayPositionalSound(void *sound, const float *position, float delay, void **handle, unsigned int group)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1D09F8(Pickup *pickup)
{
    Settings *settings = pickup->settings;
    State *data = pickup->data;
    Player *player = &D_0024AA40;

    if ((unsigned char)func_038F68((char *)player) == 0 && settings->mode.any == 0)
        func_001138(0);
    func_0287A8(data->location, settings->base);
    if (func_028748()) {
        pickup->state = 2;
        MEMCARD_SetDanSkinUnlocked__FUi(1);
    } else {
        func_0BAFC8(D_0023F070, 0x292);
        func_07E7F0((struct O07C670 *)pickup, 1);
    }
    func_1362A0(D_0022F4F0);
    if (!func_038F68((char *)player) && settings->mode.flag.keep_control == 0) {
        player->state = settings->mode.flag.restore_state != 0 ? 31 : 0;
        func_0241A8((struct Rec *)player, 1);
        func_07F6B8(1.0f);
        player->model->skeleton->link = data->link;
    }
    if (settings->mode.flag.keep_control != 0 && D_0022F4F0 == 3 && D_0021DB28 != 0)
        SND_PlayPositionalSound(D_0021DB28, pickup->position, 0.0f, 0, D_002082B8);
}
