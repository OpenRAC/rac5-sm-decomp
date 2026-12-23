/* RAC5 role
 * Symbol: func_06EAC8
 * Name: UpdateBurningObject
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Update function that replaces the one of an object while a timed
 *   damage effect runs on it. It calls the saved update function, computes the
 *   movement step of the object and deals the damage of the effect through the
 *   damage callback of the object, unless a flag of the object forbids it, and
 *   reports the result to the receiver when there is one. It then looks the
 *   slot up again, emits the particles, counts the frames down and, at the
 *   end, restores the old update function, stops the sound and frees the slot.
 * Evidence: LEVEL_01:0x074188 stores this address in the class record of an
 *   object and fills the slot of D_00205D20; LEVEL_01:0x074418 and
 *   LEVEL_01:0x074DB0 use the same table, and no direct call exists.
 *   func_06E4F8 emits smoke and flames on the bones of the object, func_073CD0
 *   takes a callback out of the chain and func_07B218 stops a voice. The
 *   movement step is passed as the point of the hit; why is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x06EAC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x06EAC8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*damage)(Object *target, float amount, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Object *source);
} Model;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Object *object);
} Class;

struct Object {
    char pad_00[0x40];
    Model *model;
    char pad_44[4];
    Class *class_48;
    char pad_4C[0x18];
    unsigned int flags;
};

typedef struct Voice {
    char pad_00[0x10];
    struct Voice **holder;
} Voice;

typedef struct {
    Object *owner;
    void (*update)(Object *object);
    unsigned int frames;
    float amount;
    float strength;
    int hit_class;
    int cause;
    char *receiver;
    Voice *voice;
} Slot;

extern int D_001C6D34;
extern Slot D_00205D20[16];

extern int func_014E20(char *receiver, int cause, Object *target, int result);
extern void func_06E4F8(Object *object, float *amount);
extern void func_073CD0(Object *object, int update);
extern void func_07AE90(Object *object, Vec4 *out, int follow, int drift);
extern void func_07B218(Voice *voice);

void func_06EAC8(Object *object);

static __inline__ Slot *Find(Object *object)
{
    Slot *slot;
    Slot *end = D_00205D20 + D_001C6D34;

    for (slot = D_00205D20; slot != end; slot++) {
        if (slot->owner == object)
            return slot;
    }
    return 0;
}

static __inline__ void Release(Slot *slot)
{
    int count;
    Slot *last;

    func_073CD0(slot->owner, (int)func_06EAC8);
    func_07B218(slot->voice);
    slot->voice = 0;
    if (slot->owner->class_48->update == func_06EAC8)
        slot->owner->class_48->update = slot->update;
    count = --D_001C6D34;
    if (count != 0) {
        last = &D_00205D20[count];
        if (slot != last) {
            *slot = *last;
            if (slot->voice != 0)
                slot->voice->holder = &slot->voice;
        }
    }
}

void func_06EAC8(Object *object)
{
    Slot *slot = Find(object);
    Object *owner;
    float strength;
    int hit_class;
    int cause;
    char *receiver;
    Vec4 step;

    if (slot == 0)
        return;
    receiver = slot->receiver;
    owner = slot->owner;
    strength = slot->strength;
    hit_class = slot->hit_class;
    cause = slot->cause;
    if (slot->update != 0)
        slot->update(object);
    func_07AE90(owner, &step, 0, 0);
    step.w = 0.0f;
    if (!(object->flags & 8) && strength != 0.0f && owner->model != 0 && owner->model->damage != 0) {
        int result = owner->model->damage(owner, strength, 0, hit_class, &step, 0, object);

        if (cause != 0 && receiver != 0)
            func_014E20(receiver, cause, owner, result);
    }
    slot = Find(object);
    if (slot != 0) {
        func_06E4F8(object, &slot->amount);
        if (--slot->frames == 0)
            Release(slot);
    }
}
