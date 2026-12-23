/* RAC5 role
 * Symbol: func_16CDB0
 * Name: SetElectroTorsoControl
 * Kind: inferred
 * Subsystem: Enemies / Electro torso
 * Confidence: medium
 * Behavior: Starts or ends the control of the electro torso by the player.
 *   When it starts, it installs the update and draw callbacks func_16CD00 and
 *   func_16CCB8, sets the health to 20, creates the linked part and prepares
 *   the weapon with func_209F30. When it ends, it removes the part and stops
 *   the weapon, the stun effect with its sound and the motion effect.
 * Evidence: LEVEL_04:0x166160 stores this function in the first field of a
 *   callback record, next to the push callback at LEVEL_04:0x166208.
 *   func_035A30 writes the health of the player and func_0845F8 removes an
 *   object. That the second argument means start or end follows from the two
 *   branches.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16CDB0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16CDB0 */
/* LEVEL_04.REL:0x166020 -- starts or ends the player's control of an electro torso. */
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

extern char D_002687E0[];

extern void func_16CD00(Object *object);
extern void func_16CCB8(Object *object);
extern void func_035A30(void *object, float health);
extern int func_035A78(int object);
extern void func_209F30(void *data, char *object, void *settings);
extern void func_0845F8(void *object, int notify);
extern void func_084758(char *item);
extern void func_08FE38(unsigned int value);
extern void func_208AA8(State *data);
extern void func_088AA8(char *sound);
extern void func_20ED08(struct S1E7138 *motion);

static inline void StopStun(Stun *stun)
{
    if (stun->effect != 0) {
        func_0845F8(stun->effect, 1);
        stun->effect = 0;
    }
    if (stun->sound != 0) {
        func_088AA8(stun->sound);
        stun->sound = 0;
    }
}

static inline void RemovePart(Part *part)
{
    func_0845F8(part, 1);
    if (part->flags & 6) {
        func_084758((char *)part);
    }
}

void func_16CDB0(Object *object, int on)
{
    State *data = object->data;

    if (on) {
        object->cls->update = func_16CD00;
        object->cls->draw = func_16CCB8;
        func_035A30(object, 20.0f);
        data->part = (Part *)func_035A78((int)object);
        func_209F30(data, (char *)object, D_002687E0);
    } else {
        RemovePart(data->part);
        func_08FE38(2);
        func_208AA8(data);
        StopStun(&data->stun);
        func_20ED08((struct S1E7138 *)data->motion);
    }
}
