/* RAC5 role
 * Symbol: func_1AF9A0
 * Name: DeactivateSentryTurret
 * Kind: descriptive
 * Subsystem: Level 06 / SentryTurret01
 * Confidence: high
 * Behavior: Shuts the actor down. It clears its row in the owner's table and
 *   decrements the owner's active count when the row is flagged, releases its
 *   slot, sound object and two records, and clears bit 4 of the target's
 *   flags. It then deletes two pairs of effect objects, clearing the current
 *   effect pointer instead when it matches, and notifies the unit bitmap
 *   helper.
 * Evidence: The class callback table names this body
 *   SentryTurret01::deactivate; func_097D08 releases an effect unless it is
 *   the current one in D_001FF398, func_095BC8 releases a slot in D_00238AF8
 *   and func_018BC0 marks the unit. The meaning of the target flag is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AF9A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1AF9A0 */
typedef unsigned char u8;

typedef struct {
    char pad00[0x18];
    u8 flags;
    char pad19[0x1C - 0x19];
} Row;

typedef struct {
    char pad00[0x58];
    u8 *rows;
} Owner;

typedef struct {
    char pad00[0x64];
    int flags;
} Target;

typedef struct {
    Owner *owner;
    char pad04[8];
    Target *target;
} Info;

typedef struct {
    unsigned short slot;
    char pad02;
    u8 set;
    char pad04[0xC];
    char *sound;
    u8 row;
    char pad15[3];
    void *first[2];
    void *second[2];
    char pad28[8];
    char *record0;
    char *record1;
    char pad38;
    u8 active;
} State;

typedef struct {
    char pad00[0x54];
    Info *info;
    State *state;
} Actor;

typedef struct {
    char pad00[0x68];
} SlotSet;

extern SlotSet D_00238AF8[];
extern void *D_001FF398;

extern void *memset(void *p, int c, unsigned int n);
extern void func_095BC8(SlotSet *set, unsigned int index);
extern void func_07CCA0(char *object, int notify);
extern void func_081168(char *record);
extern void func_097D08(void *a);
extern void func_018BC0(Actor *o);

static __inline__ void FreeSlot(SlotSet *set, unsigned short *slot)
{
    if (*slot != 0xFFFF) {
        func_095BC8(set, *slot);
        *slot = 0xFFFF;
    }
}

static __inline__ void DeleteEffect(void *effect)
{
    if (effect == D_001FF398)
        D_001FF398 = 0;
    else
        func_097D08(effect);
}

void func_1AF9A0(Actor *o)
{
    Info *info;
    State *st;
    u8 *rows;
    Row *row;
    unsigned int i;

    info = o->info;
    st = o->state;
    if (info->owner != 0) {
        rows = info->owner->rows;
        row = (Row *)(rows + st->row * 0x1C);
        if ((row->flags & 1) != 0)
            rows[0x158]--;
        memset(row, 0, 0x1C);
    }
    if (st->active != 0)
        FreeSlot(&D_00238AF8[st->set], &st->slot);
    if (st->sound != 0)
        func_07CCA0(st->sound, 1);
    if (st->record0 != 0) {
        func_081168(st->record0);
        st->record0 = 0;
    }
    if (st->record1 != 0) {
        func_081168(st->record1);
        st->record1 = 0;
    }
    if (info->target != 0)
        info->target->flags &= ~0x10;
    for (i = 0; i < 2; i++) {
        if (st->first[i] != 0) {
            DeleteEffect(st->first[i]);
            st->first[i] = 0;
            *(st->first + i) = 0;
        }
        if (st->second[i] != 0) {
            DeleteEffect(st->second[i]);
            st->second[i] = 0;
            *(st->second + i) = 0;
        }
    }
    func_018BC0(o);
}
