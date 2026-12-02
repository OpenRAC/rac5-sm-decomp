/* USA LEVEL_08.REL [0x2029B8, 0x202CC4). Pinned GNU EE link emits 708 of
 * 780 expected bytes. First difference is +0x4. Reopen with the recovered
 * lifetime of the active/free link cursors and typed instance-slot contract.
 */
typedef struct {
    unsigned char pad_00[0x14];
    float step;
    unsigned char pad_18[4];
    float duration;
} Animation;

typedef struct {
    unsigned char pad_00[8];
    float time;
    unsigned char pad_0C[0x1C];
} Frame;

typedef struct Instance {
    unsigned char pad_00[0x18];
    int flags;
    unsigned char pad_1C[0x40];
    Frame frames[2];
    unsigned char pad_AC[0x14];
    int frame;
    unsigned char pad_C4[8];
    Animation *animation;
    unsigned char pad_D0[0x44];
    unsigned int users;
    struct Instance *next;
} Instance;

typedef struct Item {
    unsigned char pad_00[0x38];
    float born;
    unsigned char pad_3C[9];
    unsigned char state;
    unsigned char pad_46[2];
    struct Item *next;
    Instance *instance;
    unsigned char pad_50[0x18];
    float lifetime;
} Item;

typedef struct {
    Item *active;
    Item *free;
} ItemLinks;

typedef struct Group {
    struct Group *next;
    unsigned char pad_04[8];
    ItemLinks *items;
    int count;
} Group;

typedef struct {
    unsigned char pad_00[0x2C];
    float scale;
} Effect;

typedef struct {
    unsigned char pad_00[8];
    Group *groups;
    unsigned char pad_0C[0x10];
    Effect *effect;
    unsigned char pad_20[0x1C];
    Instance *instances;
} Object;

extern int D_003EB1A0[];
extern Animation D_003EAFA0[2];
extern unsigned int func_003480(void);
extern void func_2032D0(char *item, float scale);
extern void func_202960(Item *item);
extern int func_210120(void *pool, Instance **instance, Animation *anim, float time, float scale);
extern void func_2102E0(int pool, Instance **instance);
extern void func_20F898(void *instance);
extern void func_20FC10(void *pool);

void func_2029B8(Object *object)
{
    float now = *(float *)(func_003480() + 0x38);
    Instance *instance;
    Group *group;

    for (instance = object->instances; instance; instance = instance->next) {
        instance->users = 0;
    }
    object->instances = 0;

    for (group = object->groups; group; group = group->next) {
        ItemLinks *items = group->items;
        Item *previous = 0;
        Item *item = items->active;
        int count = group->count;

        while (item) {
            Item *next = item->next;

            if (item->lifetime <= now - item->born) {
                func_2032D0((char *)item, object->effect->scale);
                goto recycle;
            }
            switch (item->state) {
            case 1:
                if (func_210120(D_003EB1A0, &item->instance, &D_003EAFA0[1], 0.0f, 1.0f)) {
                    item->state = 2;
                }
                break;
            case 2:
                instance = item->instance;
                if (D_003EAFA0[1].duration - 0.15f <= instance->frames[instance->frame].time + 0.033333335f
                    && instance->animation == 0) {
                    float time = D_003EAFA0[0].step + 0.15f;

                    if (D_003EAFA0[0].duration <= time) {
                        time -= D_003EAFA0[0].duration;
                    }
                    if ((unsigned char)func_210120(D_003EB1A0, &item->instance, &D_003EAFA0[0], time, 1.0f)) {
                        item->state = 0;
                    }
                }
                break;
            case 3:
                goto recycle;
            }

            instance = item->instance;
            if (instance) {
                if (instance->animation && instance->flags == 0) {
                    func_2102E0((int)D_003EB1A0, &item->instance);
                    instance = item->instance;
                }
                if (instance->users) {
                    instance->users++;
                } else {
                    instance->users = 1;
                    instance->next = object->instances;
                    object->instances = instance;
                }
            }
            previous = item;
            item = next;
            continue;
recycle:
            func_202960(item);
            if (previous) {
                previous->next = next;
            } else {
                items->active = next;
            }
            item->next = items->free;
            items->free = item;
            count--;
            item = next;
        }
        group->count = count;
    }

    for (instance = object->instances; instance; instance = instance->next) {
        func_20F898(instance);
    }
    func_20FC10(D_003EB1A0);
}
