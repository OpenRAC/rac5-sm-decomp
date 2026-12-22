/* RAC5 role
 * Symbol: func_13AA18
 * Name: ActivateCrateWeapon
 * Kind: descriptive
 * Subsystem: Multiplayer / Weapon crates
 * Confidence: medium
 * Behavior: Refuses with -1 when func_112218 rejects the three class option
 *   bytes. Otherwise it sets a busy flag, asks func_13AE90 for a weapon
 *   outside an exclusion list made of entry 2, two class bytes and, in level
 *   0x13, entry 12, and clears the flag. On success it arms the object with a
 *   30 second value, links its state record and returns 1; it returns -1 when
 *   no weapon was found.
 * Evidence: The body is the activate callback of CrateWeapon. func_13AE90
 *   loops over ids 2 to 14, skips the ids of the list and tests the others
 *   with two predicates. That D_001C3920 is the level number and that 12 is
 *   unavailable there are inferred from the comparison only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x13AA18; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x13AA18 */
typedef struct {
    char pad00[0x10];
    unsigned char b10;
    unsigned char b11;
    unsigned char pad12;
    unsigned char b13;
    unsigned char b14;
    unsigned char b15;
} Src;

typedef struct {
    int first, second, third, fourth;
} List4;

typedef struct {
    int id[3];
} List3;

typedef struct {
    char pad00[0x54];
    Src *src;
    int *out;
    char pad5C[0x70 - 0x5C];
    int w70;
} Obj;

struct Player;

extern unsigned char D_001B0D64;
extern int D_001C3920;
extern struct Player D_001D5390;
extern int func_112218(int a0, int a1, int a2);
extern int func_13AE90(Obj *o, struct Player *player, int *used, unsigned int count);
extern void func_156A68(int key, float f);
extern void func_176770(Obj *o, void *link);

static __inline__ int PickWithout4(Obj *o, List4 used)
{
    return func_13AE90(o, &D_001D5390, &used.first, 4);
}

static __inline__ int PickWithout3(Obj *o, List3 used)
{
    return func_13AE90(o, &D_001D5390, used.id, 3);
}

int func_13AA18(Obj *o)
{
    Src *s = o->src;
    int *out = o->out;
    int ok;

    *out = 0;
    if (func_112218(s->b13, s->b14, s->b15) != 0)
        return -1;
    D_001B0D64 = 1;
    if (D_001C3920 == 0x13) {
        ok = PickWithout4(o, (List4){ 2, s->b10, s->b11, 12 });
    } else {
        ok = PickWithout3(o, (List3){ { 2, s->b10, s->b11 } });
    }
    D_001B0D64 = 0;
    if (ok == 0)
        return -1;
    func_156A68((int)o, 30.0f);
    func_176770(o, out + 1);
    o->w70 = 0;
    return 1;
}
