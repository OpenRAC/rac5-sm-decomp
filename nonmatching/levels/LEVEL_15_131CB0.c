/* LEVEL_15:0x131CB0. Updates the active collision objects and adds their contact entries. */
typedef struct { float x, y, z; } Vec3;
typedef struct Callbacks Callbacks;

typedef struct {
    Callbacks *callbacks;
    Vec3 position;
} ContactObject;

typedef struct {
    char pad_00[0x24];
    Vec3 relative_position;
    unsigned short flags;
    char pad_32[2];
    Vec3 center_offset;
    float radius;
    unsigned int color;
    char pad_48[0x14];
    ContactObject contact;
} Actor;

typedef struct {
    Vec3 center;
    float radius;
    int flags;
    ContactObject *object;
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Cell;

typedef struct {
    char pad_00[8];
    Actor **actors;
    int count;
    int unknown_10;
} Sector;

typedef struct {
    char pad_000[0x3c];
    Vec3 origin;
    char pad_048[0x30];
    Vec3 axis_x, axis_y, forward;
    char pad_09c[0xd4];
    Cell *grid;
    Entry *fallback;
    int fallback_count;
    char pad_17c[0x1c];
    Sector *sectors;
    int unknown_19c;
    unsigned char *sector_indices;
    Sector *active;
} CollisionState;

extern CollisionState D_002F3D20;
extern int D_002A8B68;
extern const float D_0015DF9C, D_0015DFA0;
extern float sqrtf(float);

void func_131CB0(const Vec3 *translation)
{
    CollisionState *state = &D_002F3D20;
    int index = D_002A8B68;
    Sector *sector;
    Sector *previous;
    Actor **cursor, **end;
    float far_limit, inverse_fade;
    float forward_x, forward_y, forward_z;
    float dx, dy, dz;

    if (index <= 0)
        index = 0;
    sector = state->sectors + state->sector_indices[index];
    previous = state->active;
    if (sector != previous) {
        if (previous != 0) {
            cursor = previous->actors;
            end = cursor + previous->count;
            for (; cursor != end; ++cursor)
                (*cursor)->flags |= 0x100;
        }
        cursor = sector->actors;
        end = cursor + sector->count;
        for (; cursor != end; ++cursor) {
            Actor *actor = *cursor;
            if ((actor->flags & 0x100) == 0) {
                actor->relative_position.x = actor->contact.position.x - state->origin.x;
                actor->relative_position.y = actor->contact.position.y - state->origin.y;
                actor->relative_position.z = actor->contact.position.z - state->origin.z;
            }
        }
        previous = state->active;
        if (previous != 0) {
            cursor = previous->actors;
            end = cursor + previous->count;
            for (; cursor != end; ++cursor)
                (*cursor)->flags &= 0xfeff;
        }
        state->active = sector;
    }

    far_limit = D_0015DF9C;
    inverse_fade = 1.0f / (far_limit - D_0015DFA0);
    forward_x = state->forward.x;
    forward_y = state->forward.y;
    forward_z = state->forward.z;
    dx = translation->x;
    dy = translation->y;
    dz = translation->z;
    cursor = sector->actors;
    end = cursor + sector->count;
    for (; cursor != end; ++cursor) {
        Actor *actor = *cursor;
        float x = dx + actor->relative_position.x;
        float y = dy + actor->relative_position.y;
        float z = dz + actor->relative_position.z;
        float radius = actor->radius;
        float plane, range;
        unsigned short flags;
        Vec3 center;
        Entry *entry;

        actor->relative_position.x = x;
        actor->relative_position.y = y;
        actor->relative_position.z = z;
        plane = (x + actor->center_offset.x) * forward_x
              + (y + actor->center_offset.y) * forward_y
              + (z + actor->center_offset.z) * forward_z + radius;
        range = sqrtf(x * x + y * y + z * z) - radius;

        flags = actor->flags & 0xfffe;
        if (range < far_limit && 0.0f < plane) {
            if (D_0015DFA0 < range) {
                float scale = (far_limit - range) * inverse_fade;
                unsigned int alpha = (unsigned int)(int)(scale * 255.899993896484375f);
                actor->color = (actor->color & 0x00ffffffu) | (alpha << 24);
            } else {
                actor->color |= 0xff000000u;
            }
            flags |= 1;
        }
        actor->flags = flags;

        if (!(range < 300.0f) || (flags & 0x41) != 0x41)
            continue;
        center.x = actor->relative_position.x + actor->center_offset.x;
        center.y = actor->relative_position.y + actor->center_offset.y;
        center.z = actor->relative_position.z + actor->center_offset.z;
        radius = actor->radius;
        if ((flags & 0x80) == 0) {
            int count = state->fallback_count;
            if (count >= 256)
                continue;
            entry = state->fallback + count;
            entry->center = center;
            entry->object = &actor->contact;
            entry->radius = radius;
            entry->flags = 2;
            state->fallback_count = count + 1;
        } else {
            float x_axis = center.x * state->axis_x.x + center.y * state->axis_x.y
                         + center.z * state->axis_x.z;
            float y_axis = center.x * state->axis_y.x + center.y * state->axis_y.y
                         + center.z * state->axis_y.z;
            unsigned int col = (unsigned int)(int)((x_axis + 96.0f) * 0.0833333358168602f);
            int row = (int)((y_axis + 48.0f) * 0.0833333358168602f);
            Cell *cell;
            int count;
            if (col >= 16 || row < 0 || row >= 8)
                continue;
            cell = state->grid + (row * 16 + col);
            count = cell->count;
            if (count >= 64)
                continue;
            entry = cell->entries + count;
            entry->center = center;
            entry->object = &actor->contact;
            entry->radius = radius;
            entry->flags = 2;
            cell->count = count + 1;
        }
    }
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 1276/1336 bytes, 328 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Recover the retail grid and fallback shared store schedule using the two structurally equivalent insertion paths.
 */
