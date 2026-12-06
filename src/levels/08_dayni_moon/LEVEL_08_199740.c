/* USA Dayni Moon parent-state dispatch and reconfiguration. */
typedef struct Mob1C07C0 Mob1C07C0;

typedef struct {
    int w[11];
} Copy2C;

typedef struct {
    char pad0[0x45];
    unsigned char b45;
} Parent;

typedef struct {
    Copy2C config;
    Parent *parent;
    int w30;
    int w34;
    int w38;
    Mob1C07C0 *replacement_parent;
} Rec;

typedef struct {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x54 - 0x46];
    Rec *rec;
} Obj;

extern void func_199AB0(Obj *o, int state, int mode);
extern void func_0845F8(Obj *o, int a);
extern void func_1C07C0(Mob1C07C0 *o, Copy2C *cfg, int a2, int a3, int a4, int a5, Mob1C07C0 *parent);

void func_199740(Obj *o)
{
    Rec *r = o->rec;

    if (o->b45 == 11 || o->b45 == 12)
        goto done;
    if ((r->parent->b45 ^ 2) == 0)
        goto reconfigure;
    func_199AB0(o, o->b45, 10);
    goto done;
reconfigure:
    func_0845F8(o, 0);
    func_1C07C0((Mob1C07C0 *) o, &r->config, (int) r->parent,
               r->w30, r->w34, r->w38, r->replacement_parent);
done:
    return;
}
