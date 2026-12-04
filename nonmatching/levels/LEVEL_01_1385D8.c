/*
 * USA LEVEL_01.REL 0x1385D8 through 0x1388F8 (exclusive).
 * Pinned -O2 -G0 isolated link: 776 of 800 bytes by size,
 * 193 differing words, first differing word at +0x10.
 * Resolve the 0140B0 contract and compare the five-key decision tree and
 * callback contract with the four multiplayer variants before sharing
 * source.
 */
/* Attaches a tracking actor to an eligible subject or updates its existing owner. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;
typedef void (*Notify)(Actor *, unsigned int, unsigned int, Vec3 *, float);

typedef struct {
    unsigned char unused[0x28];
    float speed_factor;
    unsigned char gap_2c[8];
} Motion;

typedef struct {
    unsigned int field_00;
    Motion *motion;
    unsigned char gap_08[0x18];
    Notify notify;
    unsigned int key;
} ActorType;

typedef struct {
    unsigned int tracking_index;
    Actor *subject;
    Actor *owner;
    Vec3 offset;
    unsigned int field_18;
} State;

struct Actor {
    unsigned char unused[0x10];
    Vec3 velocity;
    unsigned char gap_1c[0x14];
    Vec3 position;
    float position_w;
    ActorType *type;
    unsigned char motion_index;
    unsigned char gap_45[0x13];
    State *state;
    unsigned char gap_5c[8];
    unsigned int flags;
    unsigned int argument;
    unsigned char gap_6c[0x14];
};

typedef struct {
    unsigned char unused[0x24];
    unsigned int key;
    unsigned char gap_28[0x1c];
} Template;

typedef struct {
    unsigned char unused[0x34];
    Template *entries;
    unsigned int count;
} TemplateTable;

typedef struct {
    unsigned char unused[0x130];
    int phase;
    float strength;
    unsigned int kind;
    unsigned int event;
} Notification;

extern Actor *D_002070EC, *D_002070F0;
extern TemplateTable *D_00206D90;
extern Notification D_00218D58;
extern int func_0140B0(const Vec3 *, float *, int, int, int, float);
extern float func_1366E0(void *);
extern Actor *func_07C558(Template *, unsigned int, const Actor *, int);

int func_1385D8(Actor *subject, Actor *owner, unsigned int argument)
{
    Actor *entry;
    Actor *spawned;
    TemplateTable *table;
    Template *definition = 0;
    State *state;
    unsigned int i;
    float scale;

    if (!subject || (subject->flags & 8) || !subject->type->notify)
        return 0;
    switch (subject->type->key) {
    case 0x6de6bc38:
    case 0xb132d54a:
    case 0x131380ac:
    case 0xb9cdb17c:
    case 0xeb86864b:
        return 0;
    }
    if (!func_0140B0(&subject->position, 0, 1, 0x38, 0, 0.2f))
        return 0;

    for (entry = D_002070EC; entry != D_002070F0; ++entry) {
        state = entry->state;
        if (state->subject == subject) {
            Actor *current = state->owner;
            if (current && (current->flags & 0xf) == 1) {
                float new_score = func_1366E0(owner);
                float old_score = func_1366E0(state->owner);
                if (!(old_score <= new_score))
                    continue;
            }
            state->owner = owner;
            return 0;
        }
    }

    table = D_00206D90;
    for (i = 0; i < table->count; ++i) {
        if (table->entries[i].key == 0x355e8368) {
            definition = &table->entries[i];
            break;
        }
    }
    spawned = definition ? func_07C558(definition, 0x355e8368, subject, 0xff) : 0;
    if (!spawned)
        return 0;

    state = spawned->state;
    state->subject = subject;
    state->owner = owner;
    state->tracking_index = owner->state->tracking_index;
    spawned->argument = argument;
    spawned->flags |= 0x80;
    scale = subject->type->motion[subject->motion_index].speed_factor;
    spawned->velocity.x *= scale;
    spawned->velocity.y *= scale;
    spawned->velocity.z *= scale;
    state->offset.x = spawned->position.x - subject->position.x;
    state->offset.y = spawned->position.y - subject->position.y;
    state->offset.z = spawned->position.z - subject->position.z;
    state->field_18 = 0;
    if (state->subject->type->notify) {
        float strength = D_00218D58.strength;
        if (D_00218D58.phase == 2)
            strength *= 0.5f;
        state->subject->type->notify(state->subject, D_00218D58.kind, D_00218D58.event,
                                     &spawned->position, strength);
    }
    return 1;
}
