/* RAC5 role
 * Symbol: func_181EB8
 * Name: DamageGuardedObject
 * Kind: descriptive
 * Subsystem: Moby / Damage
 * Confidence: medium
 * Behavior: Damage callback of a guarded object. Unless the object is
 *   already in mode 3 it stores a frame count made of the tuning value times
 *   the amount, passes the hit point on so that the held parts move away from
 *   it, and switches the object to mode 3. Always returns 0.
 * Evidence: The parameters follow the damage callback of the class records.
 *   func_183058 returns the tuning record of the object's level, func_203D68
 *   redirects the held motion away from a point and func_182108 changes the
 *   mode. The use of the frame count at 0xF4 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x181EB8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x181EB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xF4];
    unsigned int staggerTime;
} State;

typedef struct {
    char pad00[0x46];
    unsigned char mode;
    char pad47[0x58 - 0x47];
    State *state;
} Obj;

typedef struct {
    char pad00[0x10];
    unsigned int staggerFrames;
} Tuning;

extern char D_00278960[];

extern Tuning *func_183058(Obj *o);
extern unsigned int func_233E00(float value);
extern void func_203D68(Obj *o, Obj *attacker, const Vec3 *from, char *table, float damage);
extern void func_182108(Obj *o, unsigned char mode);

int func_181EB8(Obj *o, int event, int level, float damage, const Vec3 *from, const Vec3 *direction, Obj *attacker)
{
    State *state;

    if (o->mode == 3)
        return 0;
    state = o->state;
    state->staggerTime = func_233E00(func_183058(o)->staggerFrames * damage);
    func_203D68(o, attacker, from, D_00278960, damage);
    func_182108(o, 3);
    return 0;
}
