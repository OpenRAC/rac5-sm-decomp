/* RAC5 role
 * Symbol: func_16D8C0
 * Name: IsHeatAboveMinimum
 * Kind: inferred
 * Subsystem: Weapons / Flame weapon
 * Confidence: medium
 * Behavior: Returns 1 when the level value of the weapon state is at least
 *   one sixth. The other functions of this file update the same state: one
 *   steps two display values, one updates and draws the flame, one applies a
 *   hit to a target and adds a push along the facing direction, and one sets
 *   up or releases the effect.
 * Evidence: The level is the first float of the record at 0x58 of the
 *   object. func_20C3C0 registers a hit of the actor on a target with the
 *   level and a strength of 3 or 4, and func_20CA00 updates the flame effect.
 *   The callbacks are installed by the setup function; the weapon itself is
 *   not named here.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16EBE8
 */

/* LEVEL_08.REL:0x16EBE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Hook { char pad0[0xDC]; void (*cbA)(void *); void (*cbB)(void *); } Hook;
typedef struct Res { char pad0[0x64]; unsigned int flags; } Res;
typedef struct Aux { int pad0; void *a; void *b; } Aux;
typedef struct Ent {
    float level; char pad4[0x86]; unsigned char b8A; char pad8B[5]; Res *res;
    char m94[0xC]; Aux aux; char mAC[0x54]; char m100[0x28]; char m128[4]; char m12C[4];
} Ent;
typedef struct Obj {
    char pad0[0x20]; float v[3]; char pad2C[8]; float f34; char pad38[0xD];
    unsigned char b45; char pad46[2]; Hook *hook; char pad4C[0xC]; Ent *ent;
} Obj;
static inline void Vscale(float *out, float *a, float s)
{
    out[0] = a[0] * s;
    out[1] = a[1] * s;
    out[2] = a[2] * s;
}
extern int D_00278EA0;
extern char D_00278F38[];
extern char D_00278F18[];
extern float D_002843D0[];
extern void func_220348(const float *phase, int mode);
struct Wob;
extern void func_21FF68(struct Wob *wobble, int frozen);
extern void func_20ED60(void *p, int a, void *c);
extern void func_035B08(Ent *e, Obj *o, Res *r, void *p, int t);
extern void func_21AEB8(float a, float b, void *p, Res *r, Obj *o);
extern void func_20CA00(float f, Obj *o, void *p);
extern int func_20C3C0(float a, float b, Obj *o, Obj *target);
extern void func_0124E0(float *v);
extern void func_035A30(Obj *o, float f);
extern Res *func_035A78(Obj *o);
extern void func_0845F8(void *p, int a);
extern void func_084758(Res *r);
extern void func_08FE38(int a);
extern void func_20CCC0(Obj *o);
extern void func_088AA8(void *p);
extern void func_20ED08(void *p);
extern void func_16D938(void *);
extern void func_16D8F0(void *);

int func_16D8C0(Obj *o)
{
    return o->ent->level >= (0.16666667f * STEP);
}

/* RAC5 role
 * Symbol: func_16D8F0
 * Name: UpdateFlameWobble
 * Kind: inferred
 * Subsystem: Weapons / Flame weapon
 * Confidence: medium
 * Behavior: Second drawing callback of the weapon object. Turns the
 *   transform at 0x128 of the weapon state with func_220348 and steps the
 *   wobble record at 0x100 with func_21FF68, which stays frozen while the
 *   state byte of the object is not zero.
 * Evidence: The setup function func_16DA88 installs this function beside
 *   func_16D938. func_21FF68 advances a phase and applies the swing to a
 *   record. Which part of the weapon moves is not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16EC18
 */
void func_16D8F0(void *p)
{
    Obj *o = p;
    Ent *e = o->ent;
    func_220348((const float *)e->m128, 1);
    func_21FF68((struct Wob *)e->m100, o->b45 != 0);
}

/* RAC5 role
 * Symbol: func_16D938
 * Name: UpdateFlameWeapon
 * Kind: inferred
 * Subsystem: Weapons / Flame weapon
 * Confidence: medium
 * Behavior: Update callback of the weapon object. Updates the record at 0xAC
 *   with func_20ED60 and the attached model with func_035B08, passes the ratio
 *   of two values of the player record to func_21AEB8, and updates the flame
 *   effect with func_20CA00 and the limit of one sixth.
 * Evidence: The setup function func_16DA88 installs this function as the
 *   first callback. func_035B08 turns the attached model, and func_20CA00
 *   updates the parts of the flame from the heat of the state. The ratio uses
 *   the words at 0x96C and 0x970, which are read here as the current and the
 *   maximum amount of ammunition.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16EC60
 */
void func_16D938(void *p)
{
    Obj *o = p;
    Ent *e = o->ent;
    float *g = D_002843D0;
    func_20ED60(e->mAC, (int)o, D_00278F38);
    func_035B08(e, o, e->res, e->m12C, D_00278EA0);
    func_21AEB8(g[0x96C / 4] / g[0x970 / 4], o->f34, e->m94, e->res, o);
    func_20CA00((0.16666667f * STEP), o, D_00278F18);
}

/* RAC5 role
 * Symbol: func_16D9E0
 * Name: HitTargetWithFlame
 * Kind: descriptive
 * Subsystem: Weapons / Flame weapon
 * Confidence: medium
 * Behavior: Applies one hit of the flame to a target. Does nothing below a
 *   level of one sixth. The strength is 3, or 4 when the byte at 0x8A is set.
 *   When func_20C3C0 returns nonzero, adds 20 times the facing vector to the
 *   movement of the current slot with func_0124E0.
 * Evidence: func_20C3C0 returns 0 when the target is already in the hit
 *   table of the actor and otherwise registers the hit. func_0124E0 adds a
 *   vector to a table entry chosen by the current slot. Another function
 *   stores the address of this one in a callback record.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16ED08
 */
void func_16D9E0(Obj *o, Obj *target)
{
    Ent *e = o->ent;
    float w;
    float v[3];
    if (e->level < (0.16666667f * STEP)) return;
    w = 3.0f;
    if (e->b8A) w = 4.0f;
    if (func_20C3C0(e->level, w, o, target)) {
        Vscale(v, o->v, 20.0f);
        func_0124E0(v);
    }
}

/* RAC5 role
 * Symbol: func_16DA88
 * Name: SetFlameWeaponActive
 * Kind: descriptive
 * Subsystem: Weapons / Flame weapon
 * Confidence: medium
 * Behavior: Sets up or releases the flame effect of the weapon object. When
 *   active it installs the two callbacks, publishes the blend weight 20 with
 *   func_035A30 and keeps the record returned by func_035A78. Otherwise it
 *   shuts that record down, calls func_08FE38 with 2 and func_20CCC0 for the
 *   object, and releases the two effect handles and the record at 0xAC.
 * Evidence: func_16D938 and func_16D8F0 are stored at 0xDC and 0xE0 of the
 *   callback record of the object. func_0845F8 shuts an object down,
 *   func_084758 ends it when flag 2 or 4 is set, and func_088AA8 stops a
 *   positional sound. What func_20CCC0 does in detail is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x16EDB0
 */
void func_16DA88(Obj *o, int a)
{
    Ent *e = o->ent;
    Res *r;
    Aux *x;
    if (a) {
        o->hook->cbA = func_16D938;
        o->hook->cbB = func_16D8F0;
        func_035A30(o, 20.0f);
        e->res = func_035A78(o);
    } else {
        r = e->res;
        func_0845F8(r, 1);
        if (r->flags & 6) func_084758(r);
        func_08FE38(2);
        x = &e->aux;
        func_20CCC0(o);
        if (x->a) {
            func_0845F8(x->a, 1);
            x->a = 0;
        }
        if (x->b) {
            func_088AA8(x->b);
            x->b = 0;
        }
        func_20ED08(e->mAC);
    }
}
