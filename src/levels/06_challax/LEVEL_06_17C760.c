/* RAC5 role
 * Symbol: func_17C760
 * Name: Lvl06Controller::update
 * Kind: descriptive
 * Subsystem: Level controllers / Lvl06Controller
 * Confidence: high
 * Behavior: Frame update of the level controller. In the first frame it puts
 *   a barrier away. While the stored best wave is below 3 it sets every owned
 *   weapon slot to mode 2, calls func_0237A0 for the slots that already are in
 *   mode 2 except slot 12, sets slots 2 and 3 to mode 1 when a wave was stored
 *   before, and chooses two entries of the weapon selection; with a higher
 *   best wave it removes a helper object instead. When the player enters the
 *   exit volume or the exit flag is set, it opens the door, restores the
 *   barrier and starts a timer of 245 seconds, which it then shows and counts
 *   down. At the end it stores the reached wave when it is a new best.
 * Evidence: The class table names it Lvl06Controller::update. func_0235F8
 *   tests mode 2 of a weapon slot, func_023828 sets the mode, func_07D818
 *   tests a volume and func_0258B8 and func_025930 read and write byte 0x4C of
 *   the saved values. That the slots are weapons and the counted value is a
 *   wave is inferred from other users of the same fields; what the modes mean
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17C760; one complete USA placement
 */

/* LEVEL_06.REL:0x17C760 */
typedef struct Object Object;
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *exit;
    Object *door;
    Object *helper;
    Object *barrier;
} Vars;

struct Object {
    char pad00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Vars *vars;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[8];
    int current;
    int previous;
    int ready;
    int next;
} Weapons;

typedef struct {
    char pad000[0x30];
    float position[3];
    char pad03C[0x95C];
    Weapons weapons;
} Player;

typedef struct {
    char pad000[0x512];
    unsigned char wave;
} Challenge;

typedef struct {
    char pad00000[0x10000];
    Challenge challenge;
} Save;

extern Save *D_001E2EAC;
extern unsigned char D_001F76C4;
extern Player D_00221EC0;
extern char D_0030A320[];

extern unsigned int func_0258B8(int offset, unsigned char mask);
extern void func_025930(int index, unsigned char set, unsigned char clear);
extern int func_0235D0(int slot, int selector);
extern int func_0235F8(int slot, int selector);
extern void func_0237A0(int slot, int selector);
extern int func_023828(unsigned int slot, int mode, int selector, int apply);
extern void func_076268(Object *object, int notify);
extern int func_07D818(const TriggerVolume *volume, const float *point);
extern void func_0B0F78(int first, unsigned char second, float value);
extern int func_127FA0(void *table, int key, int value);
extern void func_17CA78(Object *object);
extern void func_17DE30(Object *object);
extern void func_17DF58(Object *object);

static inline Player *GetPlayer(void)
{
    return &D_00221EC0;
}

static inline void ChooseWeapon(Weapons *weapons)
{
    if (func_0235F8(weapons->current, -1)) {
        weapons->previous = 2;
        weapons->next = 1;
    } else if (func_0235F8(weapons->next, -1)) {
        weapons->previous = weapons->next;
        weapons->next = 1;
    } else {
        weapons->next = 0;
        weapons->previous = 1;
    }
}

static inline void SetupWeapons(Weapons *weapons, unsigned int best_wave)
{
    if (best_wave > 0) {
        func_023828(2, 1, -1, 1);
        ChooseWeapon(weapons);
    }
    if (best_wave > 0) {
        if (func_0235F8(3, -1)) {
            func_023828(3, 1, -1, 1);
        }
        ChooseWeapon(weapons);
    } else {
        weapons->next = 0;
        weapons->previous = 1;
    }
}

void func_17C760(Object *object)
{
    Vars *vars = object->vars;

    if (object->state == 0) {
        unsigned int best_wave = func_0258B8(0x4C, 0xFF);

        if (object->phase == 0) {
            func_17DF58(vars->barrier);
            if (best_wave < 3) {
                unsigned int slot;

                for (slot = 2; slot < 16; slot++) {
                    if (func_0235D0(slot, -1)) {
                        if (func_0235F8(slot, -1)) {
                            if (slot != 12) {
                                func_0237A0(slot, -1);
                            }
                        } else {
                            func_023828(slot, 2, -1, 1);
                        }
                    }
                }
                SetupWeapons(&GetPlayer()->weapons, best_wave);
            } else {
                func_076268(vars->helper, 1);
            }
            object->phase = 1;
        } else if (object->phase == 1) {
            if (GetPlayer()->weapons.ready == 1) {
                object->phase = 2;
            }
            GetPlayer()->weapons.ready = 1;
        }
        if (D_001F76C4 || func_07D818(vars->exit, GetPlayer()->position)) {
            vars->door->flags |= 0x200000;
            object->timer = 245.0f;
            object->state = 1;
            D_001F76C4 = 1;
            func_17DE30(vars->barrier);
        }
    } else if (object->state == 1) {
        object->timer -= 0.033333335f;
        func_0B0F78(0x2BE, 0x5A, object->timer);
        func_127FA0(D_0030A320, (int)func_17CA78, (int)object);
    }
    {
        Challenge *challenge = &D_001E2EAC->challenge;

        if (func_0258B8(0x4C, 0xFF) < challenge->wave) {
            func_025930(0x4C, D_001E2EAC->challenge.wave, 0xFF);
        }
    }
}
