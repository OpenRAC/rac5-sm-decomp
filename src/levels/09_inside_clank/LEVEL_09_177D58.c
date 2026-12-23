/* RAC5 role
 * Symbol: func_177D58
 * Name: DeactivateLaserTracer
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Shuts the Laser Tracer down. It finds the settings entry for the
 *   weapon's upgrade level, limited to 3, hands it to func_177958, clears the
 *   shot state and its link word, restores func_038CF0 as the hook of the
 *   carried object, and resets the weapon's beam and particle records.
 * Evidence: The body is the deactivate callback of LaserTracer. func_023920
 *   returns the gadget record of gadget 11, whose word at 0x3C is the upgrade
 *   level, and D_0037D678 is indexed in steps of 0x250 bytes.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x177D58; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x177D58 */
struct Hook {
    char pad_00[0xE0];
    void (*cb_E0)(void *actor);
};
struct Mid {
    char pad_00[0x48];
    struct Hook *hook_48;
};
struct Top {
    char pad_00[0x59C];
    struct Mid *mid_59C;
};
struct Owner {
    char pad_00[0xF8];
    int id_F8;
    char pad_FC[0xEF0];
    int f_FEC;
};
struct Node {
    struct Top *owner;
    char pad_04[0x18];
    char b_1C;
    char pad_1D[0x17];
    int w_34;
    char pad_38[8];
    int w_40;
};
struct Link {
    char pad_00[0xDC];
    int w_DC;
};
struct Obj {
    char pad_00[0x48];
    struct Link *link_48;
    char pad_4C[0xC];
    struct Node *node_58;
};
extern int func_023920(int x, int y);
extern void func_067A40(char *object, int value);
extern void func_177958(char *state);
extern void func_1769C8(struct Obj *o);
extern void func_1D2DD8(char *record);
extern void func_172080(char *record);
extern void func_171040(char *item);
extern char D_0037D678[];
extern void func_038CF0(void *actor);

void func_177D58(struct Obj *o)
{
    struct Node *n = o->node_58;
    struct Owner *w = (struct Owner *)n->owner;
    int k;
    int j;
    char *entry;
    struct Node *m;
    struct Top *top;

    k = *(int *)(func_023920(11, w->id_F8) + 0x3C);
    j = 3;
    if (k < 3)
        j = k;
    entry = D_0037D678 + j * 0x250;
    func_067A40((char *)n->owner, 0);
    ((void (*)(char *state, char *entry))func_177958)((char *)o, entry);
    func_1769C8(o);
    m = o->node_58;
    top = m->owner;
    m->b_1C = 0;
    m->w_34 = 0;
    m->w_40 = 0;
    top->mid_59C->hook_48->cb_E0 = func_038CF0;
    o->link_48->w_DC = 0;
    w->f_FEC = 0;
    func_1D2DD8((char *)n + 0x230);
    func_172080((char *)n + 0x44);
    func_171040((char *)o);
}
