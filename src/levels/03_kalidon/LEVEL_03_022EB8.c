/* RAC5 role
 * Symbol: func_022EB8
 * Name: UpdateHeldGadget
 * Kind: descriptive
 * Subsystem: Player / Gadgets
 * Confidence: high
 * Behavior: Runs the gadget a player holds. In the idle phase it turns the
 *   queued gadget or the quick select and put away buttons into a change
 *   request and updates the current, next and previous gadget records. In the
 *   swap phase it creates the model of the new gadget, removes the old one,
 *   loads its sound bank and plays the draw animation. Then it calls the
 *   update functions of the held model and shows its icon and ammunition.
 * Evidence: func_024540 and func_0244F8 read the gadget table and the
 *   player's slot, func_07C350 creates a model found by hash in the level
 *   table D_0021F410, func_07CB08 and func_0807B0 start the animation and the
 *   sound D_002095CC, and func_0B7028, func_0B7040 and func_0B6F30 set the
 *   display. The meaning of gadgets 1, 7, 14 and 20 is only partly inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x022EB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x022EB8 */
typedef struct Player Player;
typedef struct Moby Moby;

typedef struct {
    Player *player;
    void *context;
    int index;
} UpdateInfo;

typedef struct {
    char pad00[0x60];
    void (*updatePlayer)(Moby *moby, UpdateInfo *info, float dt);
} Hooks;

typedef struct {
    char pad00[0x1C];
    char *bank;
    char pad20[0x11];
    unsigned char bankId;
    char pad32[2];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[8];
    Hooks *hooks;
    char pad14[8];
    void (*update)(Moby *moby, float dt);
} Model;

struct Moby {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad46[0x12];
    Player **owner;
    char pad5C[8];
    int flags;
    char pad68[0x0C];
    unsigned short sound;
};

typedef struct {
    char pad00[0x18];
    unsigned int pressed;
} Input;

struct Player {
    char pad00[0xC0];
    Input input;
    char padDC[0x1C];
    int slot;
    char padFC[4];
    short state;
    char pad102[0x4A2];
    Moby *moby;
    char pad5A8[0x3B8];
    unsigned long flags;
    char pad968[0x30];
    int counter998;
    int counter99C;
    int gadget;
    int requested;
    int next;
    int previous;
    char pad9B0[4];
    int locked9B4;
    int locked9B8;
    int last;
    int queued;
    int phase;
    float delay;
    unsigned char kind;
    unsigned char ready;
    char pad9CE;
    unsigned char blocked;
};

typedef struct {
    char pad00[0x24];
    int mode;
    char pad28[0x136F8];
    int gadget;
    int next;
    int previous;
} Game;

typedef struct {
    unsigned int id;
    unsigned int variant;
    float delay;
    unsigned char kind;
    char pad0D[0x2B];
    unsigned int icon;
} GadgetInfo;

typedef struct {
    char pad00[0x40];
    unsigned int ammo;
} GadgetSlot;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

extern struct {
    Game *game;
} D_0020C62C;
extern Sound *D_002095CC;
extern struct {
    Table *table;
} D_0021F410;
extern char D_00230CC0[];

extern void *func_001200(void);
extern int func_022E70(Player *player);
extern void *func_0243D0(int gadget, int slot);
extern GadgetSlot *func_0244F8(int gadget, int slot);
extern GadgetInfo *func_024540(int gadget, int slot);
extern void func_038598(Player *player, unsigned short sound);
extern void func_03A0C0(Player *player);
extern Moby *func_07C350(Entry *entry, unsigned int variant, char *matrix, int mask);
extern void func_07C468(Moby *moby, int mode);
extern void func_07C5C8(Moby *moby);
extern unsigned char func_07C7E0(Moby *moby);
extern int func_07C8B0(Moby *moby, int a);
extern void func_07C938(Moby *moby, float blend, unsigned int animation);
extern void func_07CB08(Moby *moby, int animation, int b, int c, float blend, float start);
extern int func_07CC20(Moby *moby);
extern void func_0807B0(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0B6F30(int index, int value);
extern void func_0B7028(int index, unsigned int value);
extern void func_0B7040(int index, unsigned int value);
extern void func_128380(Player *player, char *bank, int id);

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *table = D_0021F410.table;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Moby *Create(unsigned int id, unsigned int variant, char *matrix)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07C350(entry, variant, matrix, 0xFF);
}

static __inline__ void PlaySound(Player *player, Sound *sound)
{
    if (sound)
        func_0807B0(player->moby, sound, 0, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

static __inline__ int IsGadget(int gadget)
{
    return gadget != 0;
}

static __inline__ void Destroy(Moby *moby)
{
    if (moby) {
        func_07C468(moby, 1);
        if (moby->flags & 6)
            func_07C5C8(moby);
    }
}

static __inline__ void RunGadget(Player *player, int start, float dt)
{
    Moby *held;

    if (start) {
        if (player->moby == 0)
            return;
        player->phase = 0;
        player->ready = 1;
        player->moby->state = 0;
        func_07C938(player->moby, 0.0f, 0);
    }
    held = player->moby;
    if (held && !(held->flags & 0x20) && held->model && held->model->update && player->ready) {
        held->model->update(held, dt);
        if (held->model->hooks->updatePlayer) {
            UpdateInfo update;

            func_03A0C0(player);
            update.context = func_001200();
            update.player = player;
            update.index = 0;
            held->model->hooks->updatePlayer(held, &update, dt);
        }
    }
}

void func_022EB8(Player *player, float dt)
{
    Input *input = &player->input;
    int start;

    if (player->state == 0x21)
        return;
    if (player->flags & 0x1000000000000000UL) {
        if (player->moby)
            player->moby->flags |= 0x20;
        return;
    }
    if (player->moby)
        player->moby->flags &= ~0x20;
    if (player->ready)
        player->last = player->gadget;
    start = 0;
    switch (player->phase) {
    case 0: {
        int queued;

        if (IsGadget(player->queued)) {
            if ((player->gadget == 1 && !func_022E70(player)) || (player->flags & 0x80000000000UL)) {
                player->previous = player->next;
                player->next = player->queued;
                player->queued = 0;
                break;
            }
        }
        if (player->blocked) {
            player->queued = 0;
            break;
        }
        queued = player->queued;
        player->queued = 0;
        if (queued != 0 && queued != player->gadget && IsGadget(queued)) {
            player->requested = queued;
        } else if (!(player->flags & 0x80000000000UL)) {
            unsigned int pressed = input->pressed;

            if (D_0020C62C.game->mode == 2 ? pressed & 0x2200 : pressed & 0x2000) {
                if (player->gadget == 1 && player->moby && func_022E70(player) && !func_07CC20(player->moby))
                    player->requested = player->next;
            } else if (pressed & 0x8000) {
                if (player->gadget != 1)
                    player->requested = 1;
            }
        }
        if (IsGadget(player->requested)) {
            player->phase = 2;
            if (player->requested == 14 || player->gadget == 14) {
                player->gadget = player->requested;
                player->requested = 0;
                player->ready = 0;
                break;
            }
            if (!player->locked9B4 && !player->locked9B8 && player->gadget != 1 && player->requested != 1 && player->requested != 20
                && player->requested != 7) {
                player->previous = player->gadget;
                player->next = player->requested;
            } else if (player->gadget == 1 && player->next != player->requested && player->requested != player->gadget) {
                player->previous = player->next;
                player->next = player->requested;
            }
            player->gadget = player->requested;
            player->requested = 0;
            player->ready = 0;
            D_0020C62C.game->gadget = player->gadget;
            D_0020C62C.game->next = player->next;
            D_0020C62C.game->previous = player->previous;
        }
        break;
    }
    case 1:
        if (func_07C8B0(player->moby, 0))
            player->phase = 2;
        break;
    case 2: {
        GadgetInfo *info = func_024540(player->gadget, player->slot);
        Moby *moby;

        if (info == 0)
            break;
        player->counter99C = 0;
        player->counter998 = 0;
        moby = Create(info->id, info->variant, D_00230CC0);
        if (moby == 0) {
            player->gadget = player->last;
            D_0020C62C.game->gadget = player->gadget;
            start = 1;
            break;
        }
        if (player->gadget == 7) {
            *moby->owner = player;
            player->gadget = player->last;
            D_0020C62C.game->gadget = player->gadget;
            start = 1;
            break;
        }
        Destroy(player->moby);
        player->moby = moby;
        if (moby) {
            Part *part = &moby->model->parts[moby->part];

            if (part->bankId < 0xFF && part->bank)
                func_128380(player, part->bank - 8, part->bankId);
        }
        moby->flags |= 0x10;
        player->delay = info->delay;
        player->kind = info->kind;
        if (player->gadget != 1 && player->moby && func_07C7E0(player->moby) >= 2) {
            player->phase = 3;
            func_07CB08(player->moby, 1, 0, 1, 0.1f, 0.0f);
            player->moby->state = 3;
            PlaySound(player, D_002095CC);
        } else {
            start = 1;
        }
        *moby->owner = player;
        if (player->moby)
            func_038598(player, player->moby->sound);
        break;
    }
    case 3:
        if ((player->moby && func_07C8B0(player->moby, 0)) || player->queued == 1)
            start = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }

    RunGadget(player, start, dt);
    if (func_0243D0(player->gadget, -1)) {
        GadgetSlot *slot = func_0244F8(player->gadget, player->slot);
        GadgetInfo *info = func_024540(player->gadget, player->slot);

        if (slot && info) {
            func_0B7028(0, slot->ammo);
            func_0B7040(0, info->icon);
            func_0B6F30(0, 0x5A);
        }
    } else {
        func_0B7040(0, 0);
        func_0B6F30(0, 0x5A);
    }
    player->blocked = 0;
}
