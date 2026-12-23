/* RAC5 role
 * Symbol: func_058288
 * Name: UpdateTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Update function of an object while a timed effect is active. It
 *   runs the saved update of the object, then sends the damage of the effect
 *   to the hit handler of the object, credits the source player and counts a
 *   kill when the result is 3. It emits the burning particles and counts the
 *   frames down. At zero it stops the sound, restores the saved update and
 *   moves the last effect into the free slot.
 * Evidence: No direct call exists; the accepted LEVEL_16:0x065070 stores
 *   this address as the update function when it starts the effect. func_057CB8
 *   is the accepted emitter of the flame particles, func_0E9900 the accepted
 *   kill counter, func_0EA238 gives the key of a weapon and func_062640 stops
 *   a sound. The slot table D_00143D58 is searched and released in the same
 *   way by the accepted LEVEL_16:0x065C98 and LEVEL_16:0x065CE8. Hit results
 *   other than 3 are not explained.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x058288; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x058288 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Player Player;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *object, int kind, float strength, int count, const Vec4 *position, const Vec4 *direction,
               Object *source);
} Class;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Object *object);
} Methods;

typedef struct {
    Player *player;
} State;

struct Object {
    char pad_00[0x40];
    Class *class_data;
    char pad_44[4];
    Methods *methods;
    char pad_4C[0xC];
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct Voice {
    char pad_00[0x10];
    struct Voice **handle;
} Voice;

typedef struct {
    Object *owner;
    void (*update)(Object *object);
    unsigned int frames;
    float amount;
    float strength;
    int hit_class;
    int weapon;
    Player *source;
    Voice *voice;
} Slot;

extern int D_001061E4;
extern Slot D_00143D58[16];

extern int func_0135B8(Player *player, int weapon, Object *object, int result);
extern int func_013698(Object *object);
extern void func_057CB8(Object *object, float *amount);
extern void func_059748(Object *object, int update);
extern void func_0622B8(Object *object, Vec4 *out, int follow, int drift);
extern void func_062640(Voice *voice);
extern void func_0E9900(Player *player, Player *victim, int key, int extra);
extern int func_0EA238(int weapon);

void func_058288(Object *object);

static __inline__ Slot *Find(Object *object)
{
    Slot *slot;
    Slot *end = D_00143D58 + D_001061E4;

    for (slot = D_00143D58; slot != end; slot++) {
        if (slot->owner == object)
            return slot;
    }
    return 0;
}

static __inline__ void Remove(Slot *slot)
{
    int count;
    Slot *last;

    func_059748(slot->owner, (int)func_058288);
    func_062640(slot->voice);
    slot->voice = 0;
    if (slot->owner->methods->update == func_058288)
        slot->owner->methods->update = slot->update;
    count = --D_001061E4;
    if (count != 0) {
        last = &D_00143D58[count];
        if (slot != last) {
            *slot = *last;
            if (slot->voice != 0)
                slot->voice->handle = &slot->voice;
        }
    }
}

void func_058288(Object *object)
{
    Slot *slot = Find(object);
    Vec4 position;

    if (slot != 0) {
        Player *source = slot->source;
        Object *owner = slot->owner;
        float strength = slot->strength;
        int hit_class = slot->hit_class;
        int weapon = slot->weapon;

        if (slot->update != 0)
            slot->update(object);
        func_0622B8(owner, &position, 0, 0);
        position.w = 0.0f;
        if (!(object->flags & 8) && strength != 0.0f && owner->class_data != 0 && owner->class_data->hit != 0) {
            int result = owner->class_data->hit(owner, 0, strength, hit_class, &position, 0, object);

            if (weapon != 0 && source != 0)
                func_0135B8(source, weapon, owner, result);
            if (func_013698(object) && weapon != 0 && source != 0 && result == 3) {
                Player *victim = object->state->player;

                func_0E9900(source, victim, func_0EA238(weapon), 0);
            }
        }
        slot = Find(object);
        if (slot != 0) {
            func_057CB8(object, &slot->amount);
            slot->frames--;
            if (slot->frames == 0)
                Remove(slot);
        }
    }
}
