/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x18AA38. 772 of 768 bytes, first differing word at +0x0 (frame size). Reopen with the state dispatch and stack layout recovered. */
typedef struct Obj Obj;
typedef struct Node Node;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x0C];
    void *part0C;
    void *part10;
    void *part14;
    char pad18[0x1C];
} ModelRecord;

typedef struct {
    char pad00[4];
    ModelRecord *records;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    Obj *trigger;
    float displacement;
    float step;
    float velocity;
} Motion;

struct Node {
    Node *next;
    char pad04[0x0B];
    unsigned char far;
    Obj *owner;
    Node **previous_link;
};

struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Model *model;
    unsigned char model_index;
    unsigned char state;
    char pad46[0x0E];
    Motion *motion;
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} SoundSettings;

typedef struct {
    char pad00[0x68];
} Region;

extern SoundSettings *D_002085B4;
extern float D_001EF29C;
extern float D_00223050[3];
extern Region D_0022F6F8[2];

extern void func_0809D0(Obj *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern int func_081D90(void *low, void *high, void *query);
extern void func_095570(Region *region, Node *node, float *low, float *high, unsigned int flags);

static __inline__ void Unlink(Node *node)
{
    if (node->previous_link != 0) {
        *node->previous_link = node->next;
        if (node->next != 0)
            node->next->previous_link = node->previous_link;
        node->previous_link = 0;
    }
}

void func_18AA38(Obj *object)
{
    Motion *motion = object->motion;

    if (object->state == 0) {
        if (motion->trigger->flags & 6) {
            SoundSettings *sound;

            object->state = 1;
            sound = D_002085B4;
            if (sound != 0)
                func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                            sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
        }
    } else if (object->state == 1) {
        int steps[2];
        int *selected;
        int count;
        float gain = D_00223050[0];
        float damping = D_00223050[1];
        float limit = D_00223050[2];
        float distance;
        Node *node;
        ModelRecord *record;
        unsigned int flags;
        float low[4];
        float high[4];

        steps[1] = 2;
        steps[0] = (int)(D_001EF29C * 59.998802185058594f);
        selected = (steps[0] < steps[1]) ? &steps[0] : &steps[1];
        count = *selected;
        if (count > 0) {
            do {
                float velocity = (0.33333334f - motion->step) * gain - motion->velocity * damping;

                motion->velocity = velocity;
                if (limit < velocity)
                    motion->velocity = limit;
                else if (velocity < -limit)
                    motion->velocity = -limit;
                motion->step += motion->velocity;
            } while (--count);
        }

        distance = motion->step;
        motion->displacement += distance;
        if (6.4f <= motion->displacement) {
            object->state = 2;
            distance -= motion->displacement - 6.4f;
        }
        object->pos[1] -= distance;
        node = object->node;
        record = &object->model->records[object->model_index];
        flags = (object->flags & 0x1420) | 1;
        if (record->part0C != 0)
            flags |= 0x80;
        if (record->part10 != 0)
            flags |= 0x100;
        if (record->part14 != 0)
            flags |= 0x200;
        if (object->model->mode == 1)
            flags |= 0x800;
        if (object->flags & 8)
            flags |= 0x400;

        if (func_081D90(low, high, node->owner) != 0) {
            int far = high[0] - low[0] > 8.0f || high[2] - low[2] > 8.0f;

            Unlink(node);
            node->far = far;
            func_095570(&D_0022F6F8[far], node, low, high, flags);
        } else {
            Unlink(node);
        }
    }
}
