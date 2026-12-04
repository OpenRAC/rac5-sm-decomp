/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_18.REL:15A0A0 804/792 B, 144 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Check the recorded player-control field and candidate count invariant against the neighboring setup and update calls.
 */

typedef struct Object Object;
typedef struct Player Player;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int flags0C, flags10, flags14;
    char pad18[0x1C];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char flags3F;
} ClassTable;

typedef struct {
    unsigned short index;
    unsigned char mode, far;
    Object *object;
} Sweep;

typedef struct { char bytes[0x68]; } SweepTable;

typedef struct {
    char pad00[0x2C];
    int mode;
} PlayerControl;

struct Player {
    char pad00[0xC0];
    PlayerControl control;
};

typedef struct {
    Player *owner;
    char pad04[0x15C];
    Sweep sweep;
    char pad168[0x0C];
    float timer;
    char pad178[0x78];
    unsigned int flags;
    Player *candidates[2];
    unsigned char candidateCount;
} State;

struct Object {
    char pad00[0x40];
    ClassTable *classes;
    unsigned char classIndex, mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    union {
        int code;
        float value;
    } first;
    float second;
    int word;
} Record;

extern SweepTable D_001DE778[];
extern Player *func_111AA0(unsigned int);
extern int func_159F78(Object *, Player *);
extern void func_036608(Player *);
extern int func_078E48(int);
extern void func_078CA8(unsigned int);
extern int func_15BA28(Object *);
extern Record *func_0181B8(Record *);
extern void func_15BAB0(Object *, PlayerControl *, float);
extern void func_15C1D8(void);
extern int func_073F50(void *, void *, void *);
extern void func_085D88(SweepTable *, unsigned int);
extern void func_0857A0(SweepTable *, Sweep *, Vec4 *, Vec4 *, unsigned int);
extern void func_15B670(Object *, Player *);
extern void func_15A3B8(Object *, float);
extern void func_15B3C8(Object *, float);

void func_15A0A0(Object *object, float step)
{
    State *state = object->state;
    Player *player;
    PlayerControl *control;
    ClassTable *classes;
    ClassEntry *entry;
    Sweep *sweep;
    Record record;
    Vec4 lo, hi;
    unsigned int i, word, flags;
    unsigned char index;
    int far;

    if (object->mode == 0) {
        if (state->timer >= 0.5f) {
            for (i = 0; i < 2; ++i) {
                player = func_111AA0(i);
                if (player && func_159F78(object, player)) {
                    index = state->candidateCount++;
                    state->candidates[index] = player;
                    state->flags |= 1;
                    func_036608(player);
                    if (func_078E48(2) & 0x1000) {
                        func_15B670(object, player);
                        break;
                    }
                }
            }
        }
    } else if (object->mode == 1) {
        player = state->owner;
        control = &player->control;
        func_036608(player);
        func_078CA8(0x10);
        if (!func_15BA28(object)) {
            if (state->timer >= 0.5f && control->mode == 0x10) {
                func_0181B8(&record);
                if (record.first.code == 4)
                    func_15BAB0(object, control, step);
            }
            sweep = &state->sweep;
            func_15C1D8();
            classes = object->classes;
            entry = &classes->entries[object->classIndex];
            word = object->flags;
            flags = (word & 0x1420) | 0x81;
            if (!entry->flags0C)
                flags = (word & 0x1420) | 1;
            if (entry->flags10)
                flags |= 0x100;
            if (entry->flags14)
                flags |= 0x200;
            if (classes->flags3F == 1)
                flags |= 0x800;
            if ((word >> 3) & 1)
                flags |= 0x400;
            flags |= 0x1000;
            if (func_073F50(&lo, &hi, sweep->object)) {
                far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
                if (sweep->index != 0xFFFF) {
                    func_085D88(&D_001DE778[sweep->far], sweep->index);
                    sweep->index = 0xFFFF;
                }
                sweep->far = far;
                func_0857A0(&D_001DE778[far], sweep, &lo, &hi, flags);
            } else if (sweep->index != 0xFFFF) {
                func_085D88(&D_001DE778[sweep->far], sweep->index);
                sweep->index = 0xFFFF;
            }
        }
    }
    func_15A3B8(object, step);
    func_15B3C8(object, step);
}
