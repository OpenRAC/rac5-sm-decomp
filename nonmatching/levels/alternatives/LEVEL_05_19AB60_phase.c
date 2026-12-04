/* Apply the Medical Outpost actor transition and update the linked record flags. */
/* USA REL, representative placement. Phase subrecord view. 204 code words differ from +0x04 and seven table entries differ.
   Revisit after the following evidence is available. Recheck the live subrecord pointer and both named rand relocations. */
typedef struct Actor Actor;
typedef struct PositionSource PositionSource;
typedef struct { float x, y, z; } Vec3;

typedef struct {
    unsigned char pad00[0xC];
    unsigned int mode_a, mode_b, mode_c;
    unsigned char pad18[0x34 - 0x18];
} EntryMode;

typedef struct {
    unsigned char pad00[4];
    EntryMode *modes;
    unsigned char pad08[0x3F - 8];
    unsigned char special;
} ActorTable;

typedef struct {
    unsigned char pad00[4];
    PositionSource *position_source;
} Motion;

typedef struct {
    float wait_time, phase, angle;
    unsigned char phase_flag;
    unsigned char pad0D[3];
} Phase;

typedef struct {
    unsigned short slot;
    unsigned char pad02, slot_group;
    unsigned char pad04[12];
    Vec3 position;
    unsigned char pad1C[4];
    int position_flag;
    unsigned char pad24[4];
    Phase phase;
    unsigned char pad38;
    unsigned char mode_flag;
} StateData;

typedef struct {
    unsigned char pad00[8];
    unsigned short flags;
    unsigned char pad0A[6];
} Record;

typedef struct {
    unsigned char pad00[0x64];
    Record *records;
} RecordGroup;

typedef struct {
    unsigned char pad00[0x2C];
    float max_wait, min_wait;
} ActorTuning;

struct Actor {
    unsigned char pad00[0x34];
    float y;
    unsigned char pad38[8];
    ActorTable *table;
    unsigned char mode, state, state_flag;
    unsigned char pad47[0x54 - 0x47];
    Motion *motion;
    StateData *data;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
};

extern ActorTuning D_001F7BC8;
extern RecordGroup D_0021B3F8[];
extern void func_07FE28(Actor *);
extern float func_07A298(Actor *, unsigned int);
extern void func_07A398(Actor *, unsigned int, float, int, int, float);
extern void func_082848(PositionSource *, Vec3 *);
extern int rand(void);

void func_19AB60(Actor *actor, unsigned int state)
{
    Motion *motion = actor->motion;
    StateData *data = actor->data;
    ActorTable *table;
    EntryMode *mode;
    unsigned int flags;
    unsigned short record_flags;
    float min_wait, span;
    Phase *phase;

    if (actor->state == state) {
        return;
    }
    if (actor->state == 5) {
        actor->flags &= ~0x40000u;
    }

    switch (state) {
    case 2:
        func_07FE28(actor);
        flags = (actor->flags & ~0x400u) | 0x20u;
        actor->flags = flags;
        table = actor->table;
        mode = &table->modes[actor->mode];
        record_flags = flags & 0x1420u;
        record_flags |= mode->mode_a ? 0x81 : 1;
        if (mode->mode_b) {
            record_flags |= 0x100;
        }
        if (mode->mode_c) {
            record_flags |= 0x200;
        }
        if (table->special == 1) {
            record_flags |= 0x800;
        }
        if (flags & 8) {
            record_flags |= 0x400;
        }
        if (data->slot != 0xFFFF) {
            D_0021B3F8[data->slot_group].records[data->slot].flags = record_flags | 0x1018;
        }
        break;
    case 3:
        actor->flags &= ~0x30u;
        phase = &data->phase;
        phase->phase = 0.0f;
        phase->phase_flag = 0;
        min_wait = D_001F7BC8.min_wait;
        span = D_001F7BC8.max_wait - min_wait;
        phase->wait_time = min_wait + span * ((float)rand() * (1.0f / 2147483648.0f));
        phase->angle = 3.1415927f;
        actor->state_flag = 0;
        actor->flags |= 0x8000000u;
        func_07A298(actor, 0);
        break;
    case 4:
        phase = &data->phase;
        phase->phase = 0.0f;
        phase->phase_flag = 0;
        min_wait = D_001F7BC8.min_wait;
        span = D_001F7BC8.max_wait - min_wait;
        phase->wait_time = min_wait + span * ((float)rand() * (1.0f / 2147483648.0f));
        phase->angle = 3.1415927f;
        actor->flags |= 0x8000000u;
        break;
    case 5:
        actor->state_flag = 0;
        actor->timer = 0.0f;
        actor->flags |= 0x40000u;
        data->mode_flag = 0;
        func_07A398(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        actor->timer = 0.0f;
        actor->state_flag = 0;
        func_07A398(actor, 2, 0.125f, 0, 1, actor->timer);
        break;
    case 7:
        func_082848(motion->position_source, &data->position);
        data->position.y = actor->y;
        actor->timer = 0.0f;
        data->position_flag = 0;
        func_07A398(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_07A398(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        actor->flags |= 0x408;
        func_07A398(actor, 7, 0.125f, 0, 1, 0.0f);
        actor->state_flag = 0;
        break;
    }

    actor->state = state;
}
