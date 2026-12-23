/* RAC5 role
 * Symbol: func_05D100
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
 *   object and fills the slot of D_00181E88; LEVEL_01:0x074418 and
 *   LEVEL_01:0x074DB0 use the same table, and no direct call exists.
 *   func_05CB30 emits smoke and flames on the bones of the object, func_05E610
 *   takes a callback out of the chain and func_0655E8 stops a voice. The
 *   movement step is passed as the point of the hit; why is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05D100, LEVEL_21.REL + 0x05D100; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05D100 */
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

extern int D_0014AD34;
extern Slot D_00181E88[16];

extern int func_013970(char *receiver, int cause, Object *target, int result);
extern void func_05CB30(Object *object, float *amount);
extern void func_05E610(Object *object, int update);
extern void func_065260(Object *object, Vec4 *out, int follow, int drift);
extern void func_0655E8(Voice *voice);

void func_05D100(Object *object);

static __inline__ Slot *Find(Object *object)
{
    Slot *slot;
    Slot *end = D_00181E88 + D_0014AD34;

    for (slot = D_00181E88; slot != end; slot++) {
        if (slot->owner == object)
            return slot;
    }
    return 0;
}

static __inline__ void Release(Slot *slot)
{
    int count;
    Slot *last;

    func_05E610(slot->owner, (int)func_05D100);
    func_0655E8(slot->voice);
    slot->voice = 0;
    if (slot->owner->class_48->update == func_05D100)
        slot->owner->class_48->update = slot->update;
    count = --D_0014AD34;
    if (count != 0) {
        last = &D_00181E88[count];
        if (slot != last) {
            *slot = *last;
            if (slot->voice != 0)
                slot->voice->holder = &slot->voice;
        }
    }
}

void func_05D100(Object *object)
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
    func_065260(owner, &step, 0, 0);
    step.w = 0.0f;
    if (!(object->flags & 8) && strength != 0.0f && owner->model != 0 && owner->model->damage != 0) {
        int result = owner->model->damage(owner, strength, 0, hit_class, &step, 0, object);

        if (cause != 0 && receiver != 0)
            func_013970(receiver, cause, owner, result);
    }
    slot = Find(object);
    if (slot != 0) {
        func_05CB30(object, &slot->amount);
        if (--slot->frames == 0)
            Release(slot);
    }
}
