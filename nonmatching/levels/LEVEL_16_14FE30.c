/* USA LEVEL_16.REL 0x14FE30, 468-byte body.
 * GNU EE trial reproduces the local body. Three sibling placements need
 * reviewed module-local call bindings before strict shared verification.
 * Verify the module-local call bindings through the strict shared resolver and review the excluded gap.
 */
typedef struct {
    char prefix[0x34];
    float height;
    char padding38[0xd];
    unsigned char state;
    char padding46[0x2a];
    float timer;
} Obj;

extern int func_150010(Obj *obj);
extern int func_150120(Obj *obj);
extern void func_1502D8(Obj *obj, void *partner, int mode);
extern int func_150488(Obj *obj);
extern void func_150C98(Obj *obj);
extern int func_150B90(Obj *obj, float step);
extern void func_150E10(Obj *obj);
extern void func_1513D8(Obj *obj, float step);
extern void func_150CF8(Obj *obj, float step);
extern void func_1511C8(Obj *obj);

void func_14FE30(Obj *obj, float step)
{
    unsigned char state = obj->state;

    if (state == 0) {
        func_150010(obj);
    } else if (state == 2) {
        func_1502D8(obj, 0, 0);
    } else if (state == 1) {
        if (!func_150488(obj))
            func_150C98(obj);
    } else if (state == 3) {
        if (!func_150010(obj) && !func_150120(obj)) {
            if (10.0f < obj->timer || obj->height < -20.0f) {
                func_1502D8(obj, 0, 1);
            } else if (func_150B90(obj, step)) {
                func_150E10(obj);
                obj->state = 4;
            }
        }
    } else if (state == 4) {
        func_1513D8(obj, step);
        func_150CF8(obj, step);
        if (!func_150010(obj))
            func_150120(obj);
    } else if (state == 5) {
        func_150CF8(obj, step);
        if (!func_150010(obj) && !func_150120(obj) && 30.0f < obj->timer)
            func_1502D8(obj, 0, 1);
    }
    func_1511C8(obj);
}
