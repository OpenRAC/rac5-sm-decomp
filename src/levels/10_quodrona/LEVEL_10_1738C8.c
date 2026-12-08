typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Owner Owner;
typedef struct Event Event;
typedef void (*Dispatch)(Event *event, int operation, float damage, int level,
                         Vec3 *value, void *owner_field, Owner *owner);

typedef struct DispatchTable {
    char pad_00[0x20];
    Dispatch notify;
} DispatchTable;

struct Event {
    char pad_00[0x40];
    DispatchTable *callbacks;
};

typedef struct State {
    char pad_00[0x1DC];
    Event *events[16];
    int count;
} State;

typedef struct Vec4_t {
    float x, y, z, w;
} Vec4_t;

struct Owner {
    char pad_00[0x20];
    char field_20[0x38];
    State *state;
};

typedef struct EventOwner {
    Owner *owner;
} EventOwner;

void func_1738C8(EventOwner *holder, Event *event, float damage, int level, Vec4_t *position)
{
    State *state = holder->owner->state;
    Owner *owner;
    Vec3 value;
    Event **events;
    int i, count;

    count = state->count;
    if (count >= 16)
        return;
    events = state->events;
    for (i = 0; i < count; ++i) {
        if (event == events[i])
            return;
    }
    state->events[state->count] = event;
    ++state->count;
    value.x = position->x;
    value.y = position->y;
    value.z = position->z;
    owner = holder->owner;
    event->callbacks->notify(event, 2, damage, level, &value, owner->field_20, owner);
}
