/* RAC5 role
 * Symbol: func_1B1B18
 * Name: UpdateQueuedSpawnState
 * Kind: inferred
 * Subsystem: Actors / Bosses
 * Confidence: medium
 * Behavior: Per-frame update of an actor state. It sets several global
 *   effect parameters for the actor's position and plays a sound with the
 *   stored volume. In sub-state 5 it waits for an animation to finish, then
 *   enters sub-state 4 and starts another one. When its countdown is 0 it
 *   launches one spawn at the next point of a ring pattern and reloads the
 *   countdown, or, with no spawn left, picks the next action and switches the
 *   actor to it; otherwise it counts down.
 * Evidence: func_084A40 and func_084C98 test and start an animation,
 *   func_1B3F30 supplies the next horizontal point, whose height is taken from
 *   D_0026F55C, and func_1B22A0 switches the state with the value from
 *   func_1B00D8. What is spawned by func_1B48D8 is still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B1B18; one complete USA placement
 */

/* LEVEL_08.REL:0x1B1B18 */
typedef struct Block {
    char pad_00[0xE4];
    char sub_E4[0x18];
    unsigned short count_FC;
    unsigned short timer_FE;
    unsigned short reload_100;
    char pad_102[0x3C4 - 0x102];
    float volume_3C4;
    unsigned char state_3C8;
} Block;

typedef struct Obj {
    char pad_00[0x30];
    char xf_30[0x15];
    unsigned char kind_45;
    char pad_46[0x58 - 0x46];
    Block *block_58;
} Obj;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern float D_0026F55C;
extern void func_003718(int a, int b, float x, float y);
extern float func_0013D8(void);
extern void func_003A58(void *dst, int flag, float a, float b);
extern void func_003400(float a, float b);
extern void func_003C58(void);
extern void func_003C08(int value);
extern int func_1B38D0(Obj *o);
extern void func_0BCE20(int a, int b, float f0, float f1);
extern int func_084A40(char *a0, int a1);
extern void func_084C98(Obj *o, int a, int b, int c, float f0, float f1);
extern int func_1B00D8(Obj *o);
extern void func_1B22A0(Obj *o, int kind, int v);
extern void func_1B3F30(float *out);
extern void func_1B48D8(void *sub, Vec3 *pos);

void func_1B1B18(Obj *o)
{
    Block *b;
    float v[2];
    Vec3 pos;
    int action;

    func_003718(100, 0, 8.0f, 1.0f);
    func_003A58(o->xf_30, 0, 1.0f, -func_0013D8());
    func_003400(0.0f, 0.0f);
    func_003C58();
    func_003C08(0);
    func_1B38D0(o);
    b = o->block_58;
    func_0BCE20(0x662, 0x5A, 1.0f, b->volume_3C4);
    if (b->state_3C8 == 5) {
        if (func_084A40((char *)o, 0) == 0)
            return;
        b->state_3C8 = 4;
        func_084C98(o, 4, 0, 1, 0.15f, 0.0f);
    }
    if (b->timer_FE == 0) {
        if (b->count_FC == 0) {
            action = func_1B00D8(o);
            func_1B22A0(o, o->kind_45, action);
            return;
        }
        func_1B3F30(v);
        pos.x = v[0];
        pos.z = v[1];
        pos.y = D_0026F55C;
        func_1B48D8(b->sub_E4, &pos);
        b->timer_FE = b->reload_100;
        b->count_FC--;
    }
    b->timer_FE--;
}
