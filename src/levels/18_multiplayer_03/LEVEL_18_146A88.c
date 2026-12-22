/* RAC5 role
 * Symbol: func_146A88
 * Name: EnemyController_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Enemy spawner
 * Confidence: medium
 * Behavior: Per-frame update of an enemy controller. When the player
 *   position lies inside its trigger volume, it shuts down its up to twelve
 *   spawned objects and, when asked for, itself. Otherwise it runs func_146BD8
 *   and, unless the state is 2, finds the next entry with func_146DE8 and
 *   builds and starts an object from it.
 * Evidence: The class table names this callback EnemyController::update.
 *   func_075B30 tests a point against a volume and func_017D60 returns the
 *   player position. func_1471D8 and func_146F50 receive the entry and a work
 *   buffer; how they share the work was not read in detail.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x146A88; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x146A88 */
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

extern void func_017D60(Vec4 *a0);
struct TriggerVolume;
extern int func_075B30(const struct TriggerVolume *volume, const float *point);
extern void func_06F008(char *record, int k);
extern void func_146BD8(Obj *o);
extern void func_1491C8(Own *own, Info *info);
extern int func_146DE8(Own *own, char *buf, float dt, unsigned char *flag);
extern void func_1471D8(char *buf, int count);
extern void func_147D48(char *buf, int count, char *a, int flag);
extern void func_146F50(char *buf, int count);

void func_146A88(Obj *o, float dt)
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
        func_017D60(&v);
        if (func_075B30((const struct TriggerVolume *)info->target, &v.x) != 0) {
            for (i = 0; i < 12; i++) {
                if (own->slots[i].rec != 0) {
                    func_06F008(own->slots[i].rec, 0);
                }
            }
            if (info->f16 != 0) {
                func_06F008((char *)o, 0);
                return;
            }
        }
    }
    func_146BD8(o);
    if (o->state == 2)
        return;
    flag = 0;
    if (own->f158 != 0) {
        func_1491C8(own, info);
    }
    count = func_146DE8(own, buf, dt, &flag);
    if (count != 0) {
        func_1471D8(buf, count);
        if (info->f14 != 0) {
            func_147D48(buf, count, own->f159, flag);
        }
        func_146F50(buf, count);
    }
}
