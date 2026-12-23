/* RAC5 role
 * Symbol: func_13C2B0
 * Name: OpenWeaponCrate
 * Kind: inferred
 * Subsystem: Multiplayer / Crates
 * Confidence: medium
 * Behavior: Breaks a weapon crate and leaves a weapon. Unless the call is
 *   silent it throws the pieces of preset 3 and starts the break sound and
 *   particles. It takes the nearest player, or a default record when there is
 *   none. The weapon number of the crate is used when it is allowed in this
 *   match; otherwise up to six random allowed weapons are tried, without
 *   repeating one. The created object gets the number, the crate is hidden and
 *   linked to it. Returns 1, or 0 when nothing could be created.
 * Evidence: func_1385E0 throws the effects of a preset, func_1801E8 plays a
 *   sound with particles, func_112F38 finds the nearest player, func_113378
 *   tests the weapon list of the match, func_13C118 picks a random allowed
 *   number that is not used yet, func_021D50 gives the weapon record of a
 *   player and func_18CE70 creates an object by its class key. The function
 *   lies between the callbacks of the class CrateWeapon.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x13C2B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x13C2B0 */
typedef struct {
    int w[8];
} Arr8;
typedef struct {
    char pad0[0x10];
    unsigned char b10;
    unsigned char b11;
    unsigned char id;
} Info;
typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Info *info;
} Obj;
typedef struct {
    char padF8[0xF8];
    int f;
} Cfg;
typedef struct {
    char pad0[0x44];
    int h;
} Ent;

extern char D_001E4210[];
extern void func_1385E0(Obj *o, int a, int b);
extern void func_1801E8(Obj *o);
extern char *func_112F38(float *p, int a);
extern int func_113378(int id);
extern Ent *func_021D50(int id, int f);
extern int func_18CE70(unsigned int hash, int h, Obj *o);
extern void func_16F540(int s0, int id);
extern void func_13C270(Obj *o, int a, int s0);
extern int func_13C118(Obj *o, char *cfg, Arr8 *arr, int n);
extern void *memset(void *, int, unsigned int);

int func_13C2B0(Obj *self, int a1, int a2)
{
    Arr8 A;
    Arr8 B;
    Info *info;
    char *cfg;
    int s0;
    int s1;
    unsigned char cnt;
    int n;

    info = self->info;
    if (!a2) {
        func_1385E0(self, 3, 0);
        func_1801E8(self);
    }
    cfg = func_112F38(self->pos, 0);
    if (!cfg)
        cfg = D_001E4210;
    if (info->id) {
        if (func_113378(info->id)) {
            s0 = func_18CE70(0x27A1E117, func_021D50(info->id, ((Cfg *)cfg)->f)->h, self);
            if (s0) {
                func_16F540(s0, info->id);
                func_13C270(self, a1, s0);
                return 1;
            }
        }
    }
    memset(&B, 0, 0x20);
    B.w[0] = info->b10;
    B.w[1] = info->b11;
    A = B;
    for (cnt = 0; cnt < 6; cnt++) {
        n = cnt + 2;
        s1 = func_13C118(self, cfg, &A, n);
        if (!s1)
            return 0;
        s0 = func_18CE70(0x27A1E117, func_021D50(s1, ((Cfg *)cfg)->f)->h, self);
        if (s0) {
            func_16F540(s0, s1);
            func_13C270(self, a1, s0);
            return 1;
        }
        A.w[n] = s1;
    }
    return 0;
}
