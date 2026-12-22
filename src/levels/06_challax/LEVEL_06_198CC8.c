/* RAC5 role
 * Symbol: func_198CC8
 * Name: HandleTimedEffectMessage
 * Kind: descriptive
 * Subsystem: Effects / Object messages
 * Confidence: medium
 * Behavior: Message 6 with time left turns the slot flag of the object on,
 *   message 7 turns it off, and message 10 tears the object down and returns
 *   3. For an object in state 2 or later whose record is not busy, subtracts
 *   the elapsed time from the timer and requests an effect; returns 2 while
 *   time is left. When the timer runs out it turns the slot flag off and
 *   either tears the object down (message 11) or releases the pooled handle
 *   and the sound of its record and enters state 7, then returns 3. Returns 1
 *   in all other cases.
 * Evidence: func_076268 is the object teardown, func_08E4A8 releases an
 *   entry of the pool at D_0021C478 and func_07A718 stops the sound record.
 *   The class that owns this callback is not identified.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x198CC8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x198CC8 */
typedef struct Pool {
    char pad_00[0x68];
} Pool;

typedef struct Rec {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
    char pad_04[0x10];
    unsigned char slot;
    char pad_15;
    unsigned char busy;
    char pad_17[0x19];
    char *sound;
    char pad_34[5];
    unsigned char active;
} Rec;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    void **slots;
    Rec *rec;
    char pad_5C[0x14];
    float timer;
} Obj;

extern Pool D_0021C478[];

extern void func_015A18(Obj *owner, int enabled, void *state, unsigned char index);
extern void func_072FC8(void *a0, unsigned int a1, int a2, int a3);
extern void func_08E4A8(Pool *pool, unsigned int index);
extern void func_07A718(char *record);
extern void func_076268(Obj *o, int notify);

static __inline__ void Release(Pool *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_08E4A8(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void ReleaseRec(Rec *rec)
{
    if (rec->active != 0) {
        Release(&D_0021C478[rec->pool], &rec->handle);
        rec->active = 0;
    }
    if (rec->sound != 0) {
        func_07A718(rec->sound);
        rec->sound = 0;
    }
}

int func_198CC8(Obj *o, int msg, float dt)
{
    void **slots;
    Rec *rec;

    slots = o->slots;
    rec = o->rec;
    if (msg == 6 && 0.0f < o->timer) {
        func_015A18(o, 1, *slots, rec->slot);
    } else if (msg != 7) {
        if (msg == 10) {
            func_076268(o, 1);
            return 3;
        }
    } else {
        func_015A18(o, 0, *slots, rec->slot);
    }
    if (o->state < 2 || rec->busy != 0)
        return 1;
    o->timer = o->timer - dt;
    func_072FC8(o, 0xFF0000FF, 1, 0);
    if (o->timer <= 0.0f) {
        func_015A18(o, 0, *slots, rec->slot);
        if (msg == 0xB) {
            func_076268(o, 1);
        } else {
            ReleaseRec(o->rec);
            o->state = 7;
        }
        return 3;
    }
    return 2;
}
