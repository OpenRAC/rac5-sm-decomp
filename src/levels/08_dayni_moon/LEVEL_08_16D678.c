/* RAC5 role
 * Symbol: func_16D678
 * Name: ClankRamTorso_HandleEvent
 * Kind: descriptive
 * Subsystem: Actors / ClankRamTorso
 * Confidence: medium
 * Behavior: Event 4 is accepted when func_1CADD8 agrees: it resets a mark
 *   and a stored value, sets state 1 and returns 2. Other events are ignored
 *   while the object's timer runs, except when the first parameter is 3.
 *   Otherwise it leaves state 1, passes the event to a sub-record handler and
 *   lowers a shared level-wide value by the time step. When that value reaches
 *   zero the linked effects are released, the object's flags are changed and
 *   its behavior callback is cleared; the value is also capped at its stored
 *   maximum. A positive time step restarts the 15 second timer and runs two
 *   sub-effects. All these paths return 0.
 * Evidence: The function lies between the update and level_setup callbacks
 *   of ClankRamTorso in the class callback table. func_1CADD8 and func_1CAD10
 *   form a start and stop pair on the same sub-record, and func_0845F8
 *   releases the linked object. The event meanings and the origin of the
 *   shared value are not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16D678; one complete USA placement
 */

/* LEVEL_08.REL:0x16D678 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x88];
    unsigned short h_88;
    unsigned char b_8A;
    char pad_8B[5];
    Obj *link_90;
    char pad_94[0xC];
    char sub_A0[0xC];
    char sub_AC[0x54];
    char sub_100[0x28];
    char sub_128[4];
} Rec;

typedef struct {
    char pad_00[0xDC];
    int w_DC;
} Hdl;

struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[2];
    Hdl *hdl_48;
    char pad_4C[8];
    int *aux_54;
    Rec *rec_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    char pad_00[0xA];
    unsigned short h_0A;
} Tune;

typedef struct {
    char pad_000[0x96C];
    float health_96C;
    float max_970;
} World;

extern Tune D_00278F18;
extern char D_00278F28[];
extern World D_002843D0;

extern int func_1CADD8(Obj *o, char *sub, char *tab);
extern void func_1CAD10(Obj *o, Obj *link, char *sub);
extern int func_20EC50(char *sub, Obj *o, int msg, int a, int b, int c, float dt, Obj *src);
extern void func_1F9DB0(int a0, Obj *o);
extern void func_0845F8(Obj *o, int a);
extern void func_08A6F8(Obj *o);
extern void func_1FC9A8(Obj *o, int a, Rec *r, int key);
extern void func_20CCC0(Obj *o);
extern void func_220288(char *sub, Obj *o, Obj *src, int z);
extern void func_21FCB0(char *sub, Obj *o, Obj *src);
extern void func_1FB3A0(void);

static __inline__ void Rearm(Rec *r, Tune *tune)
{
    if (r->b_8A != 0) {
        r->b_8A = 0;
        r->h_88 = tune->h_0A;
    }
}

int func_16D678(float dt, Obj *o, int msg, int a, int b, int c, Obj *src)
{
    int *aux;
    Rec *r;
    float t;

    aux = o->aux_54;
    r = o->rec_58;
    if (msg == 4) {
        if (func_1CADD8(o, r->sub_A0, D_00278F28) == 0) {
            return 0;
        }
        Rearm(r, &D_00278F18);
        o->state = 1;
        return 2;
    }
    if (o->timer_70 <= 0.0f || a == 3) {
        if (o->state != 0) {
            func_1CAD10(o, r->link_90, r->sub_A0);
            o->state = 0;
        }
        if (func_20EC50(r->sub_AC, o, msg, a, b, c, dt, src) != 0) {
            return 0;
        }
        t = D_002843D0.health_96C - dt;
        D_002843D0.health_96C = t;
        if (t <= 0.0f) {
            D_002843D0.health_96C = 0.0f;
            func_1F9DB0(*aux, o);
            o->flags_64 = (o->flags_64 & ~0x10) | 0x20;
            func_0845F8(r->link_90, 1);
            func_08A6F8(o);
            r->link_90 = 0;
            func_1FC9A8(o, *aux, r, 0x34BED4A8);
            func_20CCC0(o);
            o->hdl_48->w_DC = 0;
        } else if (D_002843D0.max_970 < t) {
            D_002843D0.health_96C = D_002843D0.max_970;
        }
        if (0.0f < dt) {
            o->timer_70 = 15.0f;
        }
    }
    if (0.0f < dt) {
        func_220288(r->sub_128, o, src, 1);
        func_21FCB0(r->sub_100, o, src);
        func_1FB3A0();
    }
    return 0;
}
