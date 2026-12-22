/* RAC5 role
 * Symbol: func_163540
 * Name: HandleTimedEvent
 * Kind: descriptive
 * Subsystem: Enemies / State
 * Confidence: medium
 * Behavior: Handles one event for an object that keeps an accumulated timer.
 *   It ignores every event but 7 in state 11, finishes at once on event 10,
 *   toggles an owner flag on events 6 and 7, adds the elapsed amount to the
 *   timer and, once the timer reaches the limit for the current mode, finishes
 *   or requests state 11. Otherwise it may request state 10 with a 60-tick
 *   delay. It returns 1, 2 or 3 for ignored, handled and finished.
 * Evidence: The limit is read from a table by D_0022F770 and func_028A78.
 *   func_017B58 sets or clears an owner flag and func_163700 receives the
 *   current and the wanted state. The names of the event codes are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163540; one complete USA placement
 */

/* LEVEL_02.REL:0x163540 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x64];
    float timer_64;
    char pad_68[8];
    int cool_70;
} Ext;

struct Obj {
    char pad_00[0x45];
    unsigned char state_45;
    char pad_46[0x58 - 0x46];
    Ext *ext_58;
};

extern int D_0022F770;
extern char D_0022ED80[];
extern int func_028A78(void);
extern void func_017B58(Obj *o, int enabled, void *state, unsigned char index);
extern void func_163700(Obj *o, int a, int b);
extern void func_082F58(Obj *o, int a);

int func_163540(float dt, Obj *o, int code, int flag)
{
    Ext *e;
    char *tbl;
    int idx;
    int off;
    int set;
    float lim;

    tbl = D_0022ED80;
    e = o->ext_58;
    idx = func_028A78();
    off = idx * 16 + 8;
    set = (D_0022F770 - 1) * 0x40;
    lim = *(float *)(off + set + (int)tbl);
    if (o->state_45 == 0xB && code != 7)
        return 1;
    if (code == 10) {
finish:
        func_082F58(o, 1);
        return 3;
    }
    if (code == 6 && e->timer_64 < lim) {
        func_017B58(o, 1, 0, 0);
    } else if (code == 7) {
        func_017B58(o, 0, 0, 0);
    }
    e->timer_64 += dt;
    if (o->state_45 == 9)
        return 2;
    if (lim <= e->timer_64) {
        func_017B58(o, 0, 0, 0);
        if (code == 0xB)
            goto finish;
        func_163700(o, o->state_45, 0xB);
        return 3;
    }
    if (e->cool_70 == 0 && flag != 0) {
        e->cool_70 = 0x3C;
        func_163700(o, o->state_45, 10);
    }
    return 2;
}
