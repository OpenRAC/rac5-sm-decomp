/* RAC5 role
 * Symbol: func_14D9C8
 * Name: ApplyDamageAndBreak
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a damage event for a destructible object. In state 8 it
 *   returns 1 unless the event is 7. Event 10, or event 11 when health runs
 *   out, only releases the object and returns 3. Events 6 and 7 switch a
 *   linked effect on and off, then the damage is subtracted from the health:
 *   at zero the object gets flag 8, a break impulse with two values chosen by
 *   the damage kind and state 8, and the call returns 3; otherwise it returns
 *   2, entering state 9 after 1.5 seconds without a reaction.
 * Evidence: func_1BA0A0 derives an impulse from the hit point, the direction
 *   or the source position, func_14DBD8 sets the state, and the collision node
 *   is unlinked from its list before state 8. The unit of the node timer and
 *   the names of the events are still unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14D9C8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14D9C8 */
typedef struct Node {
    struct Node *next_00;
    char pad_04[0x10];
    struct Node *prev_14;
    float f_18;
} Node;

typedef struct {
    char pad_00[0x2C];
    int w_2C;
    char pad_30[0xE];
    unsigned char b_3E;
    char pad_3F[0x1D];
    float health_5C;
} Info;

typedef struct {
    char pad_00[0x45];
    unsigned char state_45;
    char pad_46[0xE];
    Info *info_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

extern const float D_0020CA50[];
extern const float D_0020CA60[];
extern void func_076268(Obj *o, int a);
extern void func_015A18(Obj *o, int a, int w, int b);
extern void func_1BA0A0(void *p, Obj *o, float f0, float f1,
                        const float *point, const float *direction, Obj *source);
extern void func_14DBD8(Obj *o, int state);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

int func_14D9C8(float damage, Obj *o, int ev, int kind,
                const float *point, const float *direction, Obj *source)
{
    Info *info;
    Node *n;
    float left;

    info = o->info_54;
    n = o->node_58;
    if (o->state_45 == 8) {
        if (ev != 7) {
            return 1;
        }
    }
    if (ev == 10) {
release:
        func_076268(o, 1);
        return 3;
    }
    if (ev == 6 && info->health_5C > 0.0f) {
        func_015A18(o, 1, info->w_2C, info->b_3E);
    } else if (ev == 7) {
        func_015A18(o, 0, info->w_2C, info->b_3E);
    }
    left = info->health_5C - damage;
    info->health_5C = left;
    if (left <= 0.0f) {
        if (ev == 11)
            goto release;
        func_015A18(o, 0, info->w_2C, info->b_3E);
        o->flags_64 |= 8;
        func_1BA0A0((char *)info + 0x40, o, D_0020CA50[kind], D_0020CA60[kind], point, direction,
                    source);
        unlinkNode(n);
        func_14DBD8(o, 8);
        return 3;
    }
    if (o->state_45 != 9) {
        if (n->f_18 >= 1.5f) {
            n->f_18 = 0.0f;
            func_14DBD8(o, 9);
        }
    }
    return 2;
}
