/* RAC5 role
 * Symbol: func_166428
 * Name: SetAttachmentState
 * Kind: inferred
 * Subsystem: Enemies / Attachment
 * Confidence: medium
 * Behavior: Does nothing when the old and new state numbers are equal;
 *   otherwise stores the new state after its entry work. States 0 and 3 clear
 *   the partner pointer. State 1 hands the source object to the partner,
 *   starts action 0x11 on it, clears the partner from the eight slots of the
 *   holder and restarts the follow record at the anchor point. State 2 places
 *   the follow point 0.8 units behind the source object.
 * Evidence: func_1698B8 is called with the partner, its current state and an
 *   action number, and func_1665E8 snaps the object position to a pointed
 *   vector and sets two flags. The object classes involved and the meaning of
 *   the cleared follow fields are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x166428; one complete USA placement
 */

/* LEVEL_02.REL:0x166428 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Obj *owner;
    int unk_04;
    char pad_08[0x10];
    char active;
    char pad_19[0x02];
    char busy;
} Slot;

typedef struct {
    Slot slots[8];
} SlotTable;

typedef struct {
    char pad_00[0x1C];
    Obj *source;
    char pad_20[0x32];
    short timer;
    char pad_54[0x05];
    unsigned char flags;
} PartnerData;

typedef struct {
    float x;
    float z;
    int unk_08;
    int unk_0C;
    char pad_10[0x0C];
    int unk_1C;
    int unk_20;
    int unk_24;
} Follow;

typedef struct {
    int unk_00;
    Obj *partner;
    Obj *source;
    Obj *holder;
    Vec3 anchor;
    int attached;
    Follow follow;
    char pad_48[0x01];
    char mode;
    char pad_4A[0x0E];
    Obj *timed;
} State;

struct Obj {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[0x04];
    Vec3 pos;
    char pad_3C[0x09];
    unsigned char state;
    char pad_46[0x0E];
    void *data;
};

extern void func_1698B8(Obj *obj, int state, int action);
extern void func_1665E8(Obj *obj);

static __inline__ void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled3(Vec3 *dst, Vec3 *src, float scale)
{
    dst->x += src->x * scale;
    dst->y += src->y * scale;
    dst->z += src->z * scale;
}

static __inline__ void ClearSlot(Slot *slot)
{
    slot->owner = 0;
    slot->busy = 0;
    slot->active = 0;
    slot->unk_04 = 0;
}

static __inline__ void ReleaseSlot(Obj *holder, Obj *owner)
{
    SlotTable *table = (SlotTable *)holder->data;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (table->slots[i].owner == owner) {
            ClearSlot(&table->slots[i]);
            return;
        }
    }
}

static __inline__ void SetFollowPoint(Follow *follow, Vec3 *point)
{
    follow->x = point->x;
    follow->z = point->z;
}

static __inline__ void RestartFollow(State *state, Follow *follow, Vec3 *point)
{
    SetFollowPoint(follow, point);
    state->mode = 3;
    follow->unk_1C = 0;
    follow->unk_24 = 0;
    follow->unk_20 = 0;
    follow->unk_08 = 0;
    follow->unk_0C = 0;
}

void func_166428(Obj *obj, unsigned char old_state, unsigned char new_state)
{
    State *state;
    PartnerData *partner;
    Obj *source;
    Vec3 point;

    if (old_state == new_state) {
        return;
    }
    state = (State *)obj->data;
    switch (new_state) {
    case 0:
    case 3:
        state->partner = 0;
        break;
    case 1:
        partner = (PartnerData *)state->partner->data;
        partner->source = state->source;
        partner->flags &= 0xF7;
        func_1698B8(state->partner, state->partner->state, 0x11);
        ReleaseSlot(state->holder, state->partner);
        RestartFollow(state, &state->follow, &state->anchor);
        if (state->attached) {
            func_1665E8(obj);
        }
        ((PartnerData *)state->timed->data)->timer = 0;
        break;
    case 2:
        source = state->source;
        Copy3(&point, &source->pos);
        AddScaled3(&point, &source->forward, -0.8f);
        state->mode = 3;
        SetFollowPoint(&state->follow, &point);
        break;
    }
    obj->state = new_state;
}
