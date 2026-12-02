/* USA LEVEL_19.REL, 0x1591D0.
 * Pinned GNU EE and SN link. 1040/1184 bytes, 277 differing words, first at +0x0.
 * The named sqrtf site does not align.
 * Recover the three-component vector temporary and the fast-square-root fallback before comparing the named relocation again.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct Actor {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x28];
    unsigned int flags;
    char pad68[0x18];
} Actor;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0xB8];
    int id;
} Player;

typedef struct {
    Actor *effect;
    Actor *nearest;
} EffectState;

typedef struct {
    char pad00[0x10];
    int player_index;
} EffectConfig;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    EffectConfig *config;
    EffectState *state;
} Effect;

typedef struct {
    char pad00[0xC];
    Actor *actors;
    char pad10[0x14];
    unsigned int tag;
    char pad28[8];
    int count;
    char pad34[0x10];
} Group;

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int count;
} Scene;

extern Scene *D_001B5A20;
extern Vec2 D_001BEFC8;
extern const char D_001D5E68[], D_001D5E78[], D_001D5E90[], D_001D5EA8[];

extern Player *func_113490(int index);
extern float sqrtf(float value);
extern int func_0A1790(int row, int offset);
extern int func_0A19F8(int row, const char *name, int offset, unsigned int flags);
extern Actor *func_15C038(Player *player);
extern Actor *func_15AD50(Player *player);
extern Actor *func_15D158(Player *player);
extern void func_163538(Actor *effect, Vec3 *base, Vec2 *params, int mode, int word);

static __inline__ Group *find_group(Scene *scene, unsigned int tag)
{
    unsigned int i;
    Group *entry = scene->groups;

    for (i = 0; i < scene->count; ++i, ++entry) {
        if (entry->tag == tag)
            return entry;
    }
    return 0;
}

void func_1591D0(Effect *object)
{
    EffectState *state = object->state;
    Player *player = func_113490(object->config->player_index);
    Vec3 pos;
    Vec3 *target;
    Actor *actor;
    Actor *end;
    float best;
    float distance;
    int effect_mode = 0x53;

    switch (object->mode) {
    case 0:
        if (state->effect == 0)
            return;
        if (state->nearest != 0 && (state->nearest->flags & 0x26) != 0)
            state->nearest = 0;

        pos.x = player->pos.x;
        pos.y = player->pos.y;
        pos.z = player->pos.z;
        best = 1e37f;
        {
            Group *group = find_group(D_001B5A20, 0x9A64B044u);
            actor = group->actors;
            end = actor + group->count;
        }
        for (; actor != end; ++actor) {
            if ((actor->flags & 0x27) == 1) {
                float dx = pos.x - actor->pos.x;
                float dz = pos.z - actor->pos.z;
                distance = sqrtf(dx * dx + dz * dz);
                if (state->nearest == actor)
                    distance -= 5.0f;
                if (distance < best) {
                    state->nearest = actor;
                    best = distance;
                }
            }
        }

        if (state->nearest == 0)
            goto hide;
        if (best <= 20.0f && !func_0A1790(player->id - 1, -0x6D))
            func_0A19F8(player->id - 1, D_001D5E68, -0x6D, 0xFFFFFFFFu);
        D_001BEFC8.x = 1.2f;
        target = &state->nearest->pos;
        effect_mode = -1;
        break;
    case 1:
        if (!func_0A1790(player->id - 1, -0x6E))
            func_0A19F8(player->id - 1, D_001D5E78, -0x6E, 0xFFFFFFFFu);
        if (state->effect == 0)
            return;
        actor = func_15C038(player);
        if (actor == 0)
            goto hide;
        target = &actor->pos;
        D_001BEFC8.x = 2.0f;
        break;
    case 2:
        if (!func_0A1790(player->id - 1, -0x6F))
            func_0A19F8(player->id - 1, D_001D5E90, -0x6F, 0xFFFFFFFFu);
        if (state->effect == 0)
            return;
        actor = func_15AD50(player);
        if (actor == 0)
            goto hide;
        target = &actor->pos;
        D_001BEFC8.x = 2.0f;
        break;
    case 3:
        if (!func_0A1790(player->id - 1, -0x70))
            func_0A19F8(player->id - 1, D_001D5EA8, -0x70, 0xFFFFFFFFu);
        if (state->effect == 0)
            return;
        actor = func_15D158(player);
        if (actor == 0)
            goto hide;
        pos.x = actor->pos.x + actor->forward.x * -8.0f;
        pos.y = actor->pos.y + actor->forward.y * -8.0f;
        pos.z = actor->pos.z + actor->forward.z * -8.0f;
        target = &pos;
        D_001BEFC8.x = 2.5f;
        break;
    default:
        return;
    }

    func_163538(state->effect, target, &D_001BEFC8, effect_mode, -1);
    state->effect->flags &= ~0x10u;
    return;

hide:
    state->effect->flags |= 0x10;
}
