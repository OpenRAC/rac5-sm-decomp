/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x19A640. 988 of 1072 bytes on gnu-ee-trial-divpad, first differing word at +0x0. Reopen after comparing the nested search and position temporaries to the retail frame. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 a, b, delta; } Segment;
typedef struct Obj0785A0 Obj0785A0;

typedef struct {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Entry;

typedef struct {
    int pad00;
    Entry *entries;
} Config;

typedef struct {
    char pad00[0x10];
    Vec3 axis;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[4];
    Config *config;
    unsigned char index;
    char pad45[0x1F];
    unsigned int flags;
    char pad68[0x18];
} Target;

typedef struct {
    char pad00[0x0C];
    Target *objects;
    char pad10[0x20];
    int count;
} TargetList;

typedef struct {
    char pad00[8];
    TargetList *list;
    Vec3 *offset;
} Slot;

typedef struct {
    char pad00[0x0C];
    Target *target;
    char feedback[0x13D];
    unsigned char missing;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    State *state;
} Obj;

typedef struct {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 pos;
} Query;

extern Slot D_00396E80[2];
extern unsigned char D_001F4630;
extern void func_125E78(Vec3 *out, Target *matrix, Vec3 *offset);
extern void func_11A588(Vec3 *a, Vec3 *b, Segment *out);
extern int func_1118C8(Segment *query, int arg);
extern void func_0785A0(Obj0785A0 *state, void *point, int a2, int a3);
extern float sqrtf(float x);

void func_19A640(Obj *obj, Query *query)
{
    Vec3 point, best_point;
    Target *best = 0;
    Slot *best_slot = 0;
    State *state = obj->state;
    float nearest = 0.0f;
    unsigned int i;

    for (i = 0; i < 2; ++i) {
        Slot *slot = &D_00396E80[i];
        Target *target, *end;
        if (slot->list == 0)
            break;
        target = slot->list->objects;
        end = target + slot->list->count;
        for (; target != end; ++target) {
            float dx, dz, dot, distance, direction_length;
            float distance_root, direction_root;
            Vec3 probe;
            Segment segment;

            if ((target->flags & 0x407u) != 1)
                continue;
            if (slot->offset != 0)
                func_125E78(&point, target, slot->offset);
            else
                point = target->pos;
            dx = target->pos.x - query->pos.x;
            dz = target->pos.z - query->pos.z;
            dot = query->direction.x * dx + query->direction.z * dz;
            if (dot < 0.0f)
                continue;
            distance = dx * dx + dz * dz;
            if (distance < 0.0001f || 400.0f < distance)
                continue;
            direction_length = query->direction.x * query->direction.x
                             + query->direction.z * query->direction.z;
            if (direction_length < 0.0001f)
                continue;
            distance_root = sqrtf(distance);
            direction_root = sqrtf(direction_length);
            if (dot / (distance_root * direction_root) < 0.92718f)
                continue;
            if (best != 0 && !(distance < nearest))
                continue;

            probe.x = point.x + target->axis.x * 0.3f;
            probe.y = point.y + target->axis.y * 0.3f;
            probe.z = point.z + target->axis.z * 0.3f;
            func_11A588(&obj->pos, &probe, &segment);
            if (func_1118C8(&segment, 0) < 0) {
                best_point = point;
                nearest = distance;
                best = target;
                best_slot = slot;
            }
        }
    }
    if (best == 0) {
        state->target = 0;
        state->missing = 1;
        return;
    }
    if (D_001F4630 != 1) {
        if (best_slot->offset == 0) {
            float height = best->config->entries[best->index].height;
            point.x = best->pos.x + best->axis.x * height;
            point.y = best->pos.y + best->axis.y * height;
            point.z = best->pos.z + best->axis.z * height;
            func_0785A0((Obj0785A0 *)state->feedback, &point, 0, 0x3E800);
        } else {
            func_0785A0((Obj0785A0 *)state->feedback, &best_point, 0, 0x3E800);
        }
    }
    state->target = best;
}
