/* RAC5 role
 * Symbol: func_166020
 * Name: SetElectroTorsoControl
 * Kind: inferred
 * Subsystem: Enemies / Electro torso
 * Confidence: medium
 * Behavior: Starts or ends the control of the electro torso by the player.
 *   When it starts, it installs the update and draw callbacks func_165F70 and
 *   func_165F28, sets the health to 20, creates the linked part and prepares
 *   the weapon with func_1E2958. When it ends, it removes the part and stops
 *   the weapon, the stun effect with its sound and the motion effect.
 * Evidence: LEVEL_04:0x166160 stores this function in the first field of a
 *   callback record, next to the push callback at LEVEL_04:0x166208.
 *   func_0327B8 writes the health of the player and func_07FAE8 removes an
 *   object. That the second argument means start or end follows from the two
 *   branches.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x166020; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x166020 */
typedef struct Object Object;
struct S1E7138;

typedef struct {
    char pad00[0x64];
    int flags;
} Part;

typedef struct {
    int pad00;
    char *effect;
    char *sound;
} Stun;

typedef struct {
    char pad000[0xD4];
    Part *part;
    char pad0D8[0x10];
    Stun stun;
    char pad0F4[0x28];
    char motion[0x28];
} State;

typedef struct {
    char pad00[0xDC];
    void (*update)(Object *object);
    void (*draw)(Object *object);
} Class;

struct Object {
    char pad00[0x48];
    Class *cls;
    char pad4C[0xC];
    State *data;
};

extern char D_00237D50[];

extern void func_165F70(Object *object);
extern void func_165F28(Object *object);
extern void func_0327B8(void *object, float health);
extern int func_032800(int object);
extern void func_1E2958(void *data, char *object, void *settings);
extern void func_07FAE8(void *object, int notify);
extern void func_07FC48(char *item);
extern void func_08B080(unsigned int value);
extern void func_1E14D0(State *data);
extern void func_083F98(char *sound);
extern void func_1E7138(struct S1E7138 *motion);

static inline void StopStun(Stun *stun)
{
    if (stun->effect != 0) {
        func_07FAE8(stun->effect, 1);
        stun->effect = 0;
    }
    if (stun->sound != 0) {
        func_083F98(stun->sound);
        stun->sound = 0;
    }
}

static inline void RemovePart(Part *part)
{
    func_07FAE8(part, 1);
    if (part->flags & 6) {
        func_07FC48((char *)part);
    }
}

void func_166020(Object *object, int on)
{
    State *data = object->data;

    if (on) {
        object->cls->update = func_165F70;
        object->cls->draw = func_165F28;
        func_0327B8(object, 20.0f);
        data->part = (Part *)func_032800((int)object);
        func_1E2958(data, (char *)object, D_00237D50);
    } else {
        RemovePart(data->part);
        func_08B080(2);
        func_1E14D0(data);
        StopStun(&data->stun);
        func_1E7138((struct S1E7138 *)data->motion);
    }
}
