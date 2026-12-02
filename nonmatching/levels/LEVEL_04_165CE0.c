/* USA LEVEL_04 0x165CE0, pinned with gnu-ee-trial.
 * Linked body 540/584 bytes, 141 differing words.
 * First differing word at +0x0.
 * Resolve the live-register forwarding contract of the two leaf calls before revisiting the entry save layout.
 */

/* Applies the shared countdown and performs the object's expiration action. */
typedef struct O07C670 Object;
typedef struct O085B68 SoundObject;
typedef struct Obj_1D7A28 SpawnObject;
typedef struct Outer Outer;
typedef struct This1E28E0 CleanupState;
typedef struct {
    char unused[0x64];
    int flags;
} EffectObject;
typedef struct {
    float seconds;
    void *handle;
    void *sound;
} EffectState;
typedef struct {
    char unused[0x96c];
    float remaining;
    float limit;
} SharedTimer;

extern char D_002444E0[];
extern SharedTimer D_0024F950;
extern int func_1A44F0(Object *, EffectState *, const void *);
extern void func_1A4428(EffectObject *, EffectObject *, EffectState *);
extern int func_1E7080(unsigned char *, unsigned char *, float);
extern void func_1D4E30(Outer *, int);
extern void func_07FAE8(Object *, int);
extern void func_085B68(SoundObject *);
extern void func_1D7A28(SpawnObject *, int, float *, int);
extern void func_1F4C80(float *, void *, unsigned char *);
extern void func_1F46A8(float *, void *, unsigned char *);
extern void func_1D6420(void);
extern void func_07FC48(Object *);
extern void func_1E28E0(CleanupState *);

int func_165CE0(unsigned char *object, int operation, int event, unsigned long word3,
         unsigned long word4, unsigned char *source, float step)
{
    int *definition = *(int **)(object + 0x54);
    unsigned char *state = *(unsigned char **)(object + 0x58);
    EffectState *effect = (EffectState *)(state + 0xe8);
    float *cooldown = (float *)(object + 0x70);

    if (operation == 4) {
        if (func_1A44F0((Object *)object, effect, D_002444E0)) {
            object[0x45] = 1;
            return 2;
        }
        return 0;
    }

    if (*cooldown <= 0.0f || event == 3) {
        if (object[0x45]) {
            func_1A4428((EffectObject *)object, *(EffectObject **)(state + 0xd4),
                        effect);
            object[0x45] = 0;
        }
        if (func_1E7080(state + 0x11c, object, step))
            return 0;

        D_0024F950.remaining -= step;
        if (D_0024F950.remaining <= 0.0f) {
            Object *target;
            D_0024F950.remaining = 0.0f;
            func_1D4E30((Outer *)*definition, (int)object);
            *(unsigned int *)(object + 0x64) =
                (*(unsigned int *)(object + 0x64) & ~0x10U) | 0x20U;
            target = *(Object **)(state + 0xd4);
            func_07FAE8(target, 1);
            if (*(unsigned int *)((char *)target + 0x64) & 6)
                func_07FC48(target);
            func_085B68((SoundObject *)object);
            *(Object **)(state + 0xd4) = 0;
            func_1D7A28((SpawnObject *)object, *definition, (float *)state, (int)0x89c48b8cU);
            func_1E28E0((CleanupState *)state);
            *(Object **)(*(char **)(object + 0x48) + 0xdc) = 0;
        } else if (D_0024F950.limit < D_0024F950.remaining) {
            D_0024F950.remaining = D_0024F950.limit;
        }

        if (!(step > 0.0f))
            return 0;
        *cooldown = 15.0f;
    }

    if (step > 0.0f) {
        func_1F4C80((float *)(state + 0x198), object, source);
        func_1F46A8((float *)(state + 0x170), object, source);
        func_1D6420();
    }
    return 0;
}
