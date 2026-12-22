/* RAC5 role
 * Symbol: func_172F50
 * Name: UpdateActorEndStates
 * Kind: inferred
 * Subsystem: Dreamtime / Actor state update
 * Confidence: medium
 * Behavior: In state 10 it releases the actor from its group, clearing its
 *   record in the pool first, or removes the actor directly when it has no
 *   group, and returns 3. In any other state it lowers the timer by the
 *   elapsed time. State 6 keeps the record flag on while time is left and
 *   state 7 turns it off. When the timer has run out it turns the flag off,
 *   removes the actor in state 11 or switches it to state 12 otherwise, counts
 *   one more in D_00246830 while D_0022F4F0 is 7, and returns 3. Otherwise it
 *   may switch to state 11 when the last argument is set and the value at 0x40
 *   reached 3, and returns 2.
 * Evidence: func_0177D0 sets or clears a bit of the indexed record,
 *   func_07E7F0 removes an object, func_173170 changes the actor state and
 *   memset clears the released record. The names of the states and the meaning
 *   of the return codes 2 and 3 are not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x172F50; one complete USA placement
 */

/* LEVEL_07.REL:0x172F50 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x18];
    unsigned char flags_18;
    char pad_19[3];
} Rec;

typedef struct {
    Rec recs[12];
    char pad_150[8];
    unsigned char active_158;
} RecPool;

typedef struct {
    char pad_00[0x58];
    RecPool *pool_58;
} Table;

typedef struct {
    char pad_00[0x2C];
    Table *tbl_2C;
    char pad_30[8];
    void *group_38;
} Cfg;

typedef struct {
    char pad_00[0x2C];
    float t_2C;
    char pad_30[0x10];
    float f_40;
    unsigned char b_44;
    char pad_45[2];
    unsigned char b_47;
} Part;

struct Obj {
    char pad_00[0x54];
    Cfg *cfg_54;
    Part *part_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[8];
    unsigned char n_08;
    char pad_09[3];
    unsigned char m_0C;
} Counter;

extern int D_0022F4F0;
extern Counter D_00246830;
extern void *memset(void *p, int c, unsigned int n);
extern void func_07E7F0(Obj *o, int flag);
extern void func_177AE0(void *group, int index);
extern void func_0177D0(Obj *o, int enabled, Table *tbl, unsigned char index);
extern void func_173170(Obj *o, unsigned char state);

static __inline__ void FreeRec(Table *tbl, int idx)
{
    RecPool *pool = tbl->pool_58;
    Rec *rec = &pool->recs[idx];

    if (rec->flags_18 & 1)
        pool->active_158 = pool->active_158 - 1;
    memset(rec, 0, sizeof(Rec));
}


int func_172F50(float dt, Obj *o, int state, int flag)
{
    Cfg *cfg;
    Part *part;

    part = o->part_58;
    cfg = o->cfg_54;
    if (state == 10) {
        if (cfg->group_38 != 0) {
            if (part->b_44 != 0xFF) {
                FreeRec(cfg->tbl_2C, part->b_44);
                part->b_44 = 0xFF;
            }
            func_177AE0(cfg->group_38, part->b_47);
        } else {
            func_07E7F0(o, 1);
        }
        return 3;
    }
    part->t_2C = part->t_2C - dt;
    if (state == 6 && 0.0f < part->t_2C) {
        func_0177D0(o, 1, cfg->tbl_2C, part->b_44);
    } else if (state == 7) {
        func_0177D0(o, 0, cfg->tbl_2C, part->b_44);
    }
    if (part->t_2C <= 0.0f) {
        func_0177D0(o, 0, cfg->tbl_2C, part->b_44);
        if (state == 11) {
            func_07E7F0(o, 1);
        } else {
            o->flags_64 |= 8;
            func_173170(o, 12);
        }
        if (D_0022F4F0 == 7) {
            if ((unsigned int)(D_00246830.m_0C - 1) < 0x3F)
                D_00246830.n_08 = D_00246830.n_08 + 1;
        }
        return 3;
    }
    if (flag != 0) {
        if (3.0f <= part->f_40) {
            func_173170(o, 11);
            part->f_40 = 0.0f;
        }
    }
    return 2;
}
