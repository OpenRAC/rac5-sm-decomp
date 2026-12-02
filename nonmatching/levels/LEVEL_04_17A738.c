/* USA LEVEL_04 0x17A738, pinned with gnu-ee-trial.
 * Linked body 428/484 bytes, 120 differing words.
 * First differing word at +0x0.
 * Determine whether the extra GPR values forwarded by the parent are part of the shared callback contract.
 */

/* Updates the active object timer and releases the object when it expires.
 * The incoming callback ABI has opaque context slots. The accepted timer
 * helper consumes its first two GPR arguments and the float step.
 */
typedef struct O07C670 Object;
typedef struct Obj_1D7A28 SpawnObject;
typedef struct {
    char unused[0x64];
    int flags;
} EffectObject;
typedef struct {
    float seconds;
    void *handle;
    void *sound;
} EffectState;

extern char D_002444E0[];
extern float D_002273A8;
extern int func_1A44F0(Object *, EffectState *, const void *);
extern void func_1A4428(EffectObject *, EffectObject *, EffectState *);
extern int func_1E7080(unsigned char *, unsigned char *, float);
extern void func_17B240(unsigned char *);
extern void func_1D7A28(SpawnObject *, int, float *, int);
extern void func_0B84A8(int, float);
extern void func_07FAE8(Object *, int);
extern void func_1F4C80(float *, void *, unsigned char *);
extern void func_1F46A8(float *, void *, unsigned char *);

int func_17A738(unsigned char *object, int operation, unsigned long word2,
         unsigned long word3, unsigned long word4, unsigned char *source,
         float step)
{
    unsigned char *state = *(unsigned char **)(object + 0x58);
    float *timer = (float *)(state + 0x154);

    if (operation == 4) {
        if (func_1A44F0((Object *)object, (EffectState *)(state + 0xec),
                        D_002444E0)) {
            object[0x45] = 3;
            return 2;
        }
        return 0;
    }

    if (object[0x45] == 3) {
        func_1A4428((EffectObject *)object, *(EffectObject **)(state + 0xd4),
                    (EffectState *)(state + 0xec));
        object[0x45] = 0;
    }
    if (func_1E7080(state + 0xf8, object, step))
        return 0;

    if (step > 0.0f) {
        float remaining;
        if ((*(unsigned char **)(source + 0x40))[0x3f] == 1)
            remaining = *timer - step * D_002273A8;
        else
            remaining = *timer - step;
        *timer = remaining;
        if (remaining <= 0.0f) {
            int *definition = *(int **)(object + 0x54);
            func_17B240(*(unsigned char **)(state + 0xd4));
            *(unsigned char **)(state + 0xd4) = 0;
            func_1D7A28((SpawnObject *)object, *definition, (float *)state,
                        (int)0x89c48b8cU);
            func_0B84A8(*(int *)(state + 0x158), 0.0f);
            func_07FAE8((Object *)object, 1);
            return 3;
        }
    } else {
        *timer -= step;
        if (*timer > 20.0f)
            *timer = 20.0f;
    }

    func_1F4C80((float *)(state + 0x128), object, source);
    func_1F46A8((float *)(state + 0x12c), object, source);
    return 2;
}
