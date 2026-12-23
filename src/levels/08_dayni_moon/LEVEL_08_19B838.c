/* RAC5 role
 * Symbol: func_19B838
 * Name: HandlePathEnemyEvent
 * Kind: inferred
 * Subsystem: Challax / Path enemy
 * Confidence: medium
 * Behavior: Event handler of an enemy that follows a path. Returns 1 when
 *   the enemy is already dead, or when it is in state 14 or 15 and the event
 *   is not number 7. Event 10 removes it and returns 3. Events 6 and 7 set or
 *   clear a flag of its part number and remove or install its look handler. It
 *   then sets a flag of its parent and lowers a value of its record by the
 *   given amount; below zero it enters state 15, or is removed for event 11,
 *   and returns 3. In all other cases it returns 2. Unless the attacker is of
 *   one class, the enemy enters state 14 when its second counter has reached
 *   3.5, the reaction argument is set and it is not in state 6; the counter is
 *   then cleared.
 * Evidence: func_017980 sets or clears the flag of a numbered part,
 *   func_19D5D0 turns the enemy toward the player, func_19C7E8 changes its
 *   state and func_0845F8 removes an object. That the lowered value is its
 *   health is not certain, and the names of the events are not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19B838; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19B838 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x24];
    int key_24;
} Type;

typedef struct {
    char pad_00[0xE0];
    void (*upd_E0)(void *actor);
} Hdl;

typedef struct {
    char pad_00[0x28];
    float stun_28;
    char pad_2C[0x58 - 0x2C];
    char pad_58[0x88 - 0x58];
    float heat_88;
    char pad_8C[0x91 - 0x8C];
    unsigned char prev_91;
    unsigned char arg_92;
    char pad_93[0x96 - 0x93];
    unsigned char dead_96;
    char pad_97[0x15A - 0x97];
    unsigned char flag_15A;
} Ext;

typedef struct {
    char pad_00[0x58];
    Ext *ext_58;
} Parent;

typedef struct {
    char pad_00[0x2C];
    Parent *parent_2C;
} Info;

struct Obj {
    char pad_00[0x40];
    Type *type_40;
    char pad_44[1];
    unsigned char pad_45_unused;
    char pad_46[2];
    Hdl *hdl_48;
    char pad_4C[0x54 - 0x4C];
    Info *info_54;
    Ext *ext_58;
};

extern void func_017980(Obj *o, int a, int b, int c);
extern void func_19D5D0(void *actor);
extern void func_19C7E8(Obj *o, int a);
extern void func_0845F8(Obj *o, int a);

int func_19B838(float dt, Obj *o, int code, int flag, int a3, int a4, Obj *src)
{
    Ext *e;
    Info *info;
    float t;
    float h;

    e = o->ext_58;
    info = o->info_54;
    if (e->dead_96 != 0 || ((unsigned char)(((unsigned char *)o)[0x45] - 0xE) < 2 && code != 7))
        return 1;
    if (code != 10)
        goto main;
fin:
    func_0845F8(o, 1);
    return 3;
main:
    if (code == 6 && e->stun_28 > 0.0f) {
        func_017980(o, 1, (int)info->parent_2C, e->arg_92);
        o->hdl_48->upd_E0 = 0;
    } else if (code == 7) {
        func_017980(o, 0, (int)info->parent_2C, e->arg_92);
        o->hdl_48->upd_E0 = func_19D5D0;
    }
    info->parent_2C->ext_58->flag_15A = 1;
    t = e->stun_28 - dt;
    e->stun_28 = t;
    if (t < 0.0f) {
        func_017980(o, 0, (int)info->parent_2C, e->arg_92);
        if (code != 0xB) {
            func_19C7E8(o, 0xF);
            return 3;
        }
        goto fin;
    }
    if (src != 0 && src->type_40->key_24 == -0x68F8271A)
        return 2;
    h = e->heat_88;
    if (3.5f <= h) {
        if (((unsigned char *)o)[0x45] == 6)
            return 2;
        if (flag == 0)
            return 2;
        e->prev_91 = ((unsigned char *)o)[0x45];
        func_19C7E8(o, 0xE);
        e->heat_88 = 0;
    }
    return 2;
}
