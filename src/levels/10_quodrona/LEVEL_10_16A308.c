/* RAC5 role
 * Symbol: func_16A308
 * Name: EnemyController::update
 * Kind: recovered
 * Subsystem: Enemies / Controller
 * Confidence: high
 * Behavior: Per-frame update of an enemy controller. When the reference
 *   point is inside the trigger volume of the controller, it removes the
 *   objects in its twelve slots, and the controller too when its settings ask
 *   for that. It then steps its proximity light and stops in state 2.
 *   Otherwise it runs a step over its slots when objects are left to start,
 *   and collects the targets in use; for these it handles collisions among
 *   them, moves their positions when the settings ask for it and pushes them
 *   out of the circle around the player.
 * Evidence: The class table of the module names this function as the update
 *   callback of EnemyController. func_16A6E0 fills the local array and returns
 *   the number of entries, which the three following calls take as their
 *   count. func_07CCA0 removes an object, func_084D08 tests a point against a
 *   volume and func_16A4D0 steps the light. That the point of func_019938 is
 *   the player is inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x16A308; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x16A308 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char *rec;
    char pad04[0x18];
} Slot;

typedef struct {
    Slot slots[12];
    char pad150[8];
    unsigned char f158;
    char f159[1];
} Own;

typedef struct {
    char pad00[8];
    void *target;
    char pad0C[8];
    unsigned char f14;
    char pad15;
    unsigned char f16;
} Info;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    Info *info;
    Own *own;
} Obj;

extern void func_019938(Vec4 *a0);
struct TriggerVolume;
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_07CCA0(char *record, int k);
extern void func_16A4D0(Obj *o);
extern void func_16CB00(Own *own, Info *info);
extern int func_16A6E0(Own *own, char *buf, float dt, unsigned char *flag);
extern void func_16AAD0(char *buf, int count);
extern void func_16B640(char *buf, int count, char *a, int flag);
extern void func_16A848(char *buf, int count);

void func_16A308(Obj *o, float dt)
{
    Vec4 v;
    char buf[0x180];
    unsigned char flag;
    Info *info;
    Own *own;
    unsigned int i;
    int count;

    info = o->info;
    own = o->own;
    if (info->target != 0) {
        func_019938(&v);
        if (func_084D08((const struct TriggerVolume *)info->target, &v.x) != 0) {
            for (i = 0; i < 12; i++) {
                if (own->slots[i].rec != 0) {
                    func_07CCA0(own->slots[i].rec, 0);
                }
            }
            if (info->f16 != 0) {
                func_07CCA0((char *)o, 0);
                return;
            }
        }
    }
    func_16A4D0(o);
    if (o->state == 2)
        return;
    flag = 0;
    if (own->f158 != 0) {
        func_16CB00(own, info);
    }
    count = func_16A6E0(own, buf, dt, &flag);
    if (count != 0) {
        func_16AAD0(buf, count);
        if (info->f14 != 0) {
            func_16B640(buf, count, own->f159, flag);
        }
        func_16A848(buf, count);
    }
}
