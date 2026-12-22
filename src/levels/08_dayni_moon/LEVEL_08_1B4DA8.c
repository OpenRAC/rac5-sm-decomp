/* RAC5 role
 * Symbol: func_1B4DA8
 * Name: HitPlayerNearBomb
 * Kind: inferred
 * Subsystem: Enemies / Boss bomb
 * Confidence: medium
 * Behavior: Tests a sphere of the given radius at the position of a bomb
 *   against the collision shapes of the player with func_01F898. When a shape
 *   is touched, calls the damage routine func_040D98 with element 0, hit class
 *   1, the position and the bomb.
 * Evidence: The shapes and their count come from the current part of the
 *   model of the object D_0028496C. The damage is an entry of the table
 *   D_0026FA38 chosen by func_0288B8. The caller is the update of the bomb,
 *   which passes a radius that shrinks after the landing.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B4DA8; one complete USA placement
 */

/* LEVEL_08.REL:0x1B4DA8 */
struct Y {
    unsigned char b_00;
    char pad_01[3];
    int w_04;
};

struct Elem {
    char pad_00[0x10];
    struct Y *p_10;
    char pad_14[0x34 - 0x14];
};

struct X {
    char pad_00[4];
    char *base_04;
};

struct G {
    char pad_00[0x40];
    struct X *p_40;
    unsigned char b_44;
};

struct Obj {
    char pad_00[0x30];
    unsigned char b_30;
};

extern struct G *D_0028496C;
extern float D_0026FA38[];
extern unsigned int func_01F898(void *a0, void *a1, void *a2, void *a3, int t0, unsigned int t1, void *t2, float radius);
extern int func_0288B8(void);
extern void func_040D98(int a0, int a1, void *a2, int a3, void *t0, float f12);

void func_1B4DA8(struct Obj *o, float radius)
{
    unsigned char loc[0x30];
    struct G *g;
    struct Y *y;
    unsigned int r;
    void *s1;

    s1 = (char *)o + 0x30;
    g = D_0028496C;
    y = ((struct Elem *)(g->p_40->base_04 + g->b_44 * 0x34))->p_10;
    r = func_01F898(loc + 0x20, loc, loc + 0x10, s1, y->w_04, y->b_00, g, radius);
    if ((r & 0xFF) != 0) {
        func_040D98(0, 1, s1, 0, o, D_0026FA38[func_0288B8()]);
    }
}
