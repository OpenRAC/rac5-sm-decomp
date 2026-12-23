/* RAC5 role
 * Symbol: func_172AE0
 * Name: UpdateSharkagator
 * Kind: descriptive
 * Subsystem: Enemies / Sharkagator
 * Confidence: medium
 * Behavior: Per-frame update of the sharkagator. While idle it runs the
 *   proximity step for the first player and, if that does not trigger, for the
 *   second one. Otherwise it advances the animation event counter; when the
 *   attack state has played for more than 0.1 it moves to the next state,
 *   starts a sound for the caught player if none is playing, and applies the
 *   hit and an animation change to that player. When the animation ends it
 *   returns to idle, sets a flag bit and clears the caught player's meter.
 * Evidence: It is the update method of the Sharkagator class. func_172CB0
 *   receives the player, its index and the step, func_06FB28 and func_06FB50
 *   report the animation time and end, func_116FE8 is called with the player
 *   as both parties, and D_001D7CA8 holds the event times. The meaning of flag
 *   0x20 is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x172AE0; one complete USA placement
 */

/* LEVEL_16.REL:0x172AE0 */
typedef struct {
    float meters[4];
    int slot;
} State;

typedef struct {
    char prefix[0x45];
    unsigned char state, progress;
    char padding47[0x11];
    State *data;
    char padding5c[8];
    unsigned int flags;
} Obj;

typedef struct {
    char prefix[0xf4];
    int index;
} Target;

extern Target D_001E4090;
extern float D_001D7CA8[];
extern char D_001D7C68[];
extern int func_172CB0(Obj *obj, Target *target, int idx, float amount);
extern Target *func_112CE8(int slot);
extern float func_06FB28(void *obj);
extern int func_06FB50(Obj *obj, int mode);
extern int func_0A1F18(int row, int offset);
extern int func_0A2180(int row, const void *sound, int key, unsigned int duration);
extern void func_116FE8(void *a, void *b, char *record, int mode);
extern void func_0385E0(char *obj, int value);

void func_172AE0(Obj *obj, float step)
{
    State *data = obj->data;
    unsigned int i;

    if (obj->state == 0) {
        if (func_172CB0(obj, &D_001E4090, 0, step))
            return;
        for (i = 0; i < 1; i++) {
            Target *target = func_112CE8(1);
            if (target != 0 && func_172CB0(obj, target, 1, step))
                break;
        }
        return;
    }

    if (func_06FB28(obj) >= D_001D7CA8[obj->progress])
        obj->progress++;

    if (obj->state == 1 && 0.1f < func_06FB28(obj)) {
        Target *target;

        obj->state = 2;
        target = func_112CE8(data->slot);
        if (target != 0) {
            if (!func_0A1F18(target->index - 1, -100))
                func_0A2180(target->index - 1, D_001D7C68, -100, 0xFFFFFFFFU);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_116FE8(target, target, 0, 0);
            } while (0);
            func_0385E0((char *)target, 0x29);
        }
        return;
    }
    if (obj->state == 2 && func_06FB50(obj, 0)) {
        obj->state = 0;
        obj->flags |= 0x20;
        obj->data->meters[obj->data->slot] = 0.0f;
    }
}
