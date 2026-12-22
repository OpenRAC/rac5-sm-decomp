/* RAC5 role
 * Symbol: func_04C7F0
 * Name: EnterVerticalSpringMotion
 * Kind: descriptive
 * Subsystem: Actor movement / State entry
 * Confidence: medium
 * Behavior: Starts a damped vertical motion state for an actor. Plays a
 *   sound at the attached object when it is loaded, clears the two state
 *   halfwords, starts pose 0x24 with a 0.3 blend and starts two effects at the
 *   actor's position. Sets both the current and the wanted height to the
 *   actor's Y, the vertical velocity to the supplied value, and a timer to 10
 *   when the global selector is 16 or about 1 otherwise.
 * Evidence: func_077DD0 starts a positional sound and func_046DF0 starts a
 *   pose. The retained update at LEVEL_01 0x0537E0 moves the height at +0x2DC
 *   toward +0x2E0 with the velocity at +0x2E4, uses the timer at +0xA98 and
 *   repeats the same two effects. D_001C7BCC and D_001C7BD0 hold particle
 *   table handles set up elsewhere, so func_0FD258 is taken to start the two
 *   effects. The situation that starts the state, the value given to
 *   func_021D38 and the call to func_167D00 are not explained.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x04C7F0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x04C7F0 */
/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0534C8.c
   (LEVEL_01.REL 0x0534C8, matched in PR #476), placed at 0x0583F0. Calls and data
   use this module's local addresses. */
typedef struct Rec {
    char p0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

typedef struct Obj {
    char p0[0x30];
    int i30;
    float f34;
    char p38[0x108 - 0x38];
    short h108;
    short h10A;
    char p10C[0x1B8 - 0x10C];
    int i1B8;
    char p1BC[0x2DC - 0x1BC];
    float f2DC;
    float f2E0;
    float f2E4;
    char p2E8[0x59C - 0x2E8];
    void *p59C;
    char p5A0[0x5AC - 0x5A0];
    void *p5AC;
    char p5B0[0xA98 - 0x5B0];
    float fA98;
} Obj;

extern Rec *D_001C7A10;
extern void *D_001C7BCC[];
extern void *D_001C7BD0;
extern const int D_001ED970;
extern char D_00206210[];
extern char D_00206260[];

extern void func_077DD0(void *a0, void *a1, int a2, int a3, int a4, int a5, int a6, int a7,
                        float f12, float f13, float f14, float f15);
extern int func_046DF0(void *s, int a, int b, int c, float f1, float f2);
extern void func_167D00(void *a0);
extern void func_0FD258(void *a0, void *a1, void *a2, float f12, float f13);
extern void func_021D38(void *object, int value);

static __inline__ void Spawn(void *h)
{
    if (D_001C7A10 != 0) {
        func_077DD0(h, D_001C7A10, 0, 0, 0, 0, 0, 1, D_001C7A10->f14, D_001C7A10->f18, D_001C7A10->f1C, D_001C7A10->f20);
    }
}

static __inline__ void SetScale(Obj *s, float f, int l)
{
    s->f2E4 = f;
    s->fA98 = (l == 16) ? 10.0f : 1.00001991f;
}

void func_04C7F0(Obj *s, float f)
{
    Spawn(s->p59C);
    s->h108 = 0;
    s->h10A = 0;
    func_046DF0(s, 0x24, 0, 1, 0.3f, 0.0f);
    if (s->p5AC != 0) {
        ((int (*)(void *a0))func_167D00)(s->p5AC);
    }
    s->f2DC = s->f2E0 = s->f34;
    func_0FD258(D_001C7BCC[0], &s->i30, D_00206210, 0.52359879f, 1.04719758f);
    func_0FD258(D_001C7BD0, &s->i30, D_00206260, 1.04719758f, 1.48352981f);
    SetScale(s, f, D_001ED970);
    s->i1B8 = 0;
    func_021D38(s, 1);
}
