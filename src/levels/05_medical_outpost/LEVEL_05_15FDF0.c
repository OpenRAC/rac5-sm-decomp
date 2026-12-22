/* RAC5 role
 * Symbol: func_15FDF0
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
 *   callback of EnemyController. func_1601C8 fills the local array and returns
 *   the number of entries, which the three following calls take as their
 *   count. func_079CF8 removes an object, func_082088 tests a point against a
 *   volume and func_15FFB8 steps the light. That the point of func_0198C0 is
 *   the player is inferred.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x15FDF0; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x15FDF0 */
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

extern void func_0198C0(Vec4 *a0);
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);
extern void func_079CF8(char *record, int k);
extern void func_15FFB8(Obj *o);
extern void func_162428(Own *own, Info *info);
extern int func_1601C8(Own *own, char *buf, float dt, unsigned char *flag);
extern void func_1605B8(char *buf, int count);
extern void func_161128(char *buf, int count, char *a, int flag);
extern void func_160330(char *buf, int count);

void func_15FDF0(Obj *o, float dt)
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
        func_0198C0(&v);
        if (func_082088((const struct TriggerVolume *)info->target, &v.x) != 0) {
            for (i = 0; i < 12; i++) {
                if (own->slots[i].rec != 0) {
                    func_079CF8(own->slots[i].rec, 0);
                }
            }
            if (info->f16 != 0) {
                func_079CF8((char *)o, 0);
                return;
            }
        }
    }
    func_15FFB8(o);
    if (o->state == 2)
        return;
    flag = 0;
    if (own->f158 != 0) {
        func_162428(own, info);
    }
    count = func_1601C8(own, buf, dt, &flag);
    if (count != 0) {
        func_1605B8(buf, count);
        if (info->f14 != 0) {
            func_161128(buf, count, own->f159, flag);
        }
        func_160330(buf, count);
    }
}
