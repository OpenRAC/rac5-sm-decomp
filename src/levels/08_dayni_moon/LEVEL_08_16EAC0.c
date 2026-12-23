/* RAC5 role
 * Symbol: func_16EAC0
 * Name: ClankSpikeTorso_HandleEvent
 * Kind: descriptive
 * Subsystem: Actors / Clank spike torso
 * Confidence: medium
 * Behavior: Event 4 sets state 1 and returns 2 when func_1CADD8 agrees, else
 *   returns 0. Other events do nothing while the object's timer runs, except
 *   when the second value is 3. Otherwise it leaves state 1, passes the event
 *   to a sub-record handler (returning 0 when that one takes it) and lowers a
 *   shared level value by the time step. When that value reaches zero the
 *   linked object and effects are released, the object's flags change and its
 *   behavior callback is cleared; the value is also capped at its stored
 *   maximum. A positive time step restarts the 15 second timer and runs two
 *   sub-effects. Returns 2.
 * Evidence: The address lies between ClankSpikeTorso::update
 *   (LEVEL_08:0x16E858) and ClankSpikeTorso::level_setup (LEVEL_08:0x16EEA8)
 *   in the class callback table, and the body follows the accepted handler of
 *   ClankRamTorso in the same module. The event meanings are not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16EAC0; one complete USA placement
 */

/* LEVEL_08.REL:0x16EAC0 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x2C];
    Obj *link_2C;
    char pad_30[0xC];
    char sub_3C[0xC];
    char sub_48[0x54];
    char sub_9C[0x28];
    char sub_C4[4];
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
    char pad_000[0x96C];
    float health_96C;
    float max_970;
} World;

extern char D_00279F78[];
extern World D_002843D0;

extern int func_1CADD8(Obj *o, char *sub, char *tab);
extern void func_1CAD10(Obj *o, Obj *link, char *sub);
extern int func_20EC50(char *sub, Obj *o, int msg, int a, int b, int c, float dt, Obj *src);
extern void func_1F9DB0(int a0, Obj *o);
extern void func_0845F8(Obj *o, int a);
extern void func_08A6F8(Obj *o);
extern void func_1FC9A8(Obj *o, int a, Rec *r, int key);
extern void func_220288(char *sub, Obj *o, Obj *src, int z);
extern void func_21FCB0(char *sub, Obj *o, Obj *src);
extern void func_1FB3A0(void);

int func_16EAC0(float dt, Obj *o, int msg, int a, int b, int c, Obj *src)
{
    int *aux;
    Rec *r;
    float t;

    aux = o->aux_54;
    r = o->rec_58;
    if (msg == 4) {
        if (func_1CADD8(o, r->sub_3C, D_00279F78) == 0) {
            return 0;
        }
        o->state = 1;
        return 2;
    }
    if (o->timer_70 <= 0.0f || a == 3) {
        if (o->state != 0) {
            func_1CAD10(o, r->link_2C, r->sub_3C);
            o->state = 0;
        }
        if (func_20EC50(r->sub_48, o, msg, a, b, c, dt, src) != 0) {
            return 0;
        }
        t = D_002843D0.health_96C - dt;
        D_002843D0.health_96C = t;
        if (t <= 0.0f) {
            D_002843D0.health_96C = 0.0f;
            func_1F9DB0(*aux, o);
            o->flags_64 = (o->flags_64 & ~0x10) | 0x20;
            func_0845F8(r->link_2C, 1);
            func_08A6F8(o);
            r->link_2C = 0;
            func_1FC9A8(o, *aux, r, 0xB00385E8);
            o->hdl_48->w_DC = 0;
        } else if (D_002843D0.max_970 < t) {
            D_002843D0.health_96C = D_002843D0.max_970;
        }
        if (0.0f < dt) {
            o->timer_70 = 15.0f;
        }
    }
    if (0.0f < dt) {
        func_220288(r->sub_C4, o, src, 1);
        func_21FCB0(r->sub_9C, o, src);
        func_1FB3A0();
    }
    return 2;
}
