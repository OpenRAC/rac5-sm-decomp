/* RAC5 role
 * Symbol: func_17E6B0
 * Name: HutDoor_Update
 * Kind: descriptive
 * Subsystem: Moby classes / Hut door
 * Confidence: high
 * Behavior: Update of the HutDoor class. The door opens when a target is
 *   within its range, a living member of its partner group or a watched object
 *   is inside its volume, or the player is inside a second volume; watched
 *   objects that are no longer active leave the list. It slides open and
 *   closed along its direction on a spring, plays the opening and closing
 *   sounds and refreshes its bounds in the collision grid.
 * Evidence: func_01BE98 looks for a target near the door, func_084D08 tests
 *   a point against a volume, D_00210918 holds the style with the distance,
 *   the speed and the sounds, D_0022B4F8 is the spring and func_0955E0 files
 *   the bounds. The class callback table names HutDoor::update for this
 *   address.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x17E6B0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x17E6B0 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

typedef struct Params {
    Object *watched_00[10];
    void *volume_28;
    void *player_volume_2C;
    Object *group_30;
    float range_34;
} Params;

typedef struct Node {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char wide_03;
    Object *owner_04;
} Node;

typedef struct State {
    Node node_00;
    Vec3 direction_08;
    float moved_14;
    float step_18;
    float velocity_1C;
    unsigned char watched_count_20;
    unsigned char style_21;
} State;

typedef struct Member {
    Object *object_00;
    char pad_04[0x18];
} Member;

typedef struct Group {
    Member members_00[12];
} Group;

struct Object {
    char pad_00[0x30];
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    char pad_46[0xE];
    Params *params_54;
    void *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct Style {
    unsigned int variant_id_00;
    Vec3 offset_04;
    float distance_10;
    float speed_14;
    Sound *open_sound_18;
    Sound *close_sound_1C;
} Style;

typedef struct Spring {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct Grid {
    char bytes[0x68];
} Grid;

typedef struct Player {
    char pad_00[0x30];
    Vec4 position_30;
} Player;

extern float D_001F829C;
extern Style D_00210918[];
extern const Spring D_0022B4F8;
extern Grid D_00238AF8[];
extern Player D_0023E540;

extern float fabsf(float x);
extern Object *func_01BE98(const Vec4 *center, int include, int exclude, int kinds, int shape, float radius);
extern void func_081000(Object *object, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_0823F0(void *low, void *high, void *object);
extern int func_084D08(const void *volume, const Vec4 *point);
extern void func_0955E0(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095BC8(Grid *grid, int id);

static inline int IsNearZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveNode(Grid *grid, Node *node)
{
    if (node->id_00 != 0xFFFF) {
        func_095BC8(grid, node->id_00);
        node->id_00 = 0xFFFF;
    }
}

static inline void FileNode(Node *node, Vec4 *low, Vec4 *high, int wide, unsigned int flags)
{
    RemoveNode(&D_00238AF8[node->wide_03], node);
    node->wide_03 = wide;
    func_0955E0(&D_00238AF8[wide], node, low, high, flags);
}

static inline void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0823F0(&low, &high, node->owner_04))
        FileNode(node, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveNode(&D_00238AF8[node->wide_03], node);
}

static inline const int *Min(const int *a, const int *b)
{
    return (*a < *b) ? a : b;
}

static inline void StepSpring(float *position, float *velocity, float target, const Spring *spring)
{
    int most = 2;
    int wanted = (int)(D_001F829C * 59.998802f);
    int steps = *Min(&wanted, &most);
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;

    if (steps > 0) {
        do {
            *velocity = (target - *position) * stiffness - *velocity * damping;
            if (*velocity > limit) {
                *velocity = limit;
            } else if (*velocity < -limit) {
                *velocity = -limit;
            }
            *position += *velocity;
        } while (--steps != 0);
    }
}

static inline void AddScaled(Vec4 *d, const Vec3 *s, float scale)
{
    d->x += s->x * scale;
    d->y += s->y * scale;
    d->z += s->z * scale;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_081000(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline int IsInside(const void *volume, const Player *player)
{
    return func_084D08(volume, &player->position_30);
}

void func_17E6B0(Object *object)
{
    State *state = object->state_58;
    Params *params = object->params_54;
    Style *style = &D_00210918[state->style_21];
    Object *group;
    float range = params->range_34;
    int open = 0;
    int i;
    int j;

    if (!(unsigned char)IsNearZero(range))
        open = func_01BE98(&object->position_30, 0xA9, 0x81, 2, 0, range) != 0;
    group = params->group_30;
    if (group) {
        for (j = 0; j < 12 && !open; j++) {
            Object *member = ((Group *)group->state_58)->members_00[j].object_00;

            if (member && (member->flags_64 & 0xF) == 1)
                open = func_084D08(params->volume_28, &member->position_30);
        }
    }
    for (i = 0; i < state->watched_count_20 && !open; i++) {
        Object *watched = params->watched_00[i];

        if ((watched->flags_64 & 0xF) != 1) {
            state->watched_count_20--;
            if (i == state->watched_count_20)
                break;
            params->watched_00[i] = params->watched_00[state->watched_count_20];
            watched = params->watched_00[i];
        }
        open = func_084D08(params->volume_28, &watched->position_30);
    }
    if (!open && params->player_volume_2C)
        open = IsInside(params->player_volume_2C, &D_0023E540) != 0;

    if (open && object->mode_45 < 2) {
        object->mode_45 = 3;
        PlaySound(object, style->open_sound_18);
    } else if (!open && (object->mode_45 == 2 || object->mode_45 == 3)) {
        object->mode_45 = 1;
        PlaySound(object, style->close_sound_1C);
    }

    switch (object->mode_45) {
    case 3: {
        float left;

        StepSpring(&state->step_18, &state->velocity_1C, style->speed_14, &D_0022B4F8);
        left = style->distance_10 - state->moved_14;
        if (left <= state->step_18) {
            state->moved_14 = style->distance_10;
            AddScaled(&object->position_30, &state->direction_08, left);
            state->step_18 = 0.0f;
            state->velocity_1C = 0.0f;
            object->mode_45 = 2;
        } else {
            AddScaled(&object->position_30, &state->direction_08, state->step_18);
            state->moved_14 += state->step_18;
        }
        MoveNode(&state->node_00, GetRegionFlags(object) | 0x2000);
        break;
    }
    case 1:
        StepSpring(&state->step_18, &state->velocity_1C, -D_00210918[state->style_21].speed_14, &D_0022B4F8);
        if (state->step_18 + state->moved_14 <= 0.0f) {
            AddScaled(&object->position_30, &state->direction_08, -state->moved_14);
            state->velocity_1C = state->step_18 = state->moved_14 = 0.0f;
            object->mode_45 = 0;
        } else {
            AddScaled(&object->position_30, &state->direction_08, state->step_18);
            state->moved_14 += state->step_18;
        }
        MoveNode(&state->node_00, GetRegionFlags(object) | 0x2000);
        break;
    }
}
