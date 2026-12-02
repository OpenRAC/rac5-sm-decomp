/* Updates a MiniTurretRocket, tracing the next step and handling impact or
 * expiry.
 * USA LEVEL_24.REL at 0x1732F8. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_24.REL at 0x1732F8, 296/320 bytes, 76 differing words, first at
 * +0xC.
 * The trace helper receives two output areas, two vector pointers, three
 * integer values and the step in the first FP argument. Reopen after
 * recovering the scratch record layout and the two entry paths to the impact
 * block.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj {
    char pad0[0x20];
    Vec4 direction;
    Vec4 position;
    char pad40[0x30];
    float timer;
} Obj;

typedef struct {
    char pad0[0x14];
    float pitch, spread, inner, outer;
} Sound;

typedef struct Voice Voice;

extern int func_01FC78(Vec4 *hit, char *trace, Vec4 *position, Vec4 *direction,
                        int flags, int a, int b, float step);
extern unsigned int func_022010(unsigned int index);
extern void func_07B0B0(Obj *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char prio, int b0,
                        float pitch, float spread, float inner, float outer);
extern void func_076D68(Obj *object, int notify);

void func_1732F8(Obj *object)
{
    Vec4 hit;
    char trace[32];

    if (object->timer != 0.0f) {
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            goto impact;
    }
    if ((unsigned char)func_01FC78(&hit, trace, &object->position,
                                  &object->direction, 0x28, 0, 0, 0.6f) != 0) {
        Sound *sound;
impact:
        sound = (Sound *)func_022010(3);
        if (sound != 0)
            func_07B0B0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->pitch, sound->spread, sound->inner, sound->outer);
        func_076D68(object, 1);
        return;
    }
    object->position.x += object->direction.x * 0.6f;
    object->position.y += object->direction.y * 0.6f;
    object->position.z += object->direction.z * 0.6f;
}
