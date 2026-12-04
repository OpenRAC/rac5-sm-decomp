/* USA LEVEL_16.REL 0x172AE0, 460-byte body.
 * Measured pinned links 444 bytes with 113 differing words.
 * The first differing byte is at +0x4.
 * Recover the state-name and duration-helper contracts and review state field lifetimes through the reset.
 */
typedef struct {
    float meters[4];
    int slot;
} State;

typedef struct {
    char prefix[0x45];
    unsigned char state, progress;
    char padding47[0x11];
    State *data;
    char padding5c[8];
    unsigned int flags;
} Obj;

typedef struct {
    char prefix[0xf4];
    int index;
} Target;

extern Target D_001E4090;
extern float D_001D7CA8[];
extern char D_001D7C68[];
extern int func_172CB0(Obj *obj, Target *target, int idx, float amount);
extern Target *func_112CE8(int slot);
extern float func_06FB28(void *obj);
extern int func_06FB50(Obj *obj, int mode);
extern int func_0A1F18(int row, int offset);
extern void func_0A2180(int row, char *record, int offset, unsigned int flags);
extern void func_116FE8(void *a, void *b, char *record, int mode);
extern void func_0385E0(char *obj, int value);

void func_172AE0(Obj *obj, float step)
{
    State *data = obj->data;

    if (obj->state == 0) {
        if (!func_172CB0(obj, &D_001E4090, 0, step)) {
            Target *other = func_112CE8(1);
            if (other)
                func_172CB0(obj, other, 1, step);
        }
        return;
    }

    if (D_001D7CA8[obj->progress] <= func_06FB28(obj))
        ++obj->progress;

    if (obj->state == 1) {
        if (0.1f < func_06FB28(obj)) {
            Target *target;
            obj->state = 2;
            target = func_112CE8(data->slot);
            if (target) {
                if (!func_0A1F18(target->index - 1, -100))
                    func_0A2180(target->index - 1, D_001D7C68, -100, 0xffffffffU);
                func_116FE8(target, target, 0, 0);
                func_0385E0((char *)target, 0x29);
            }
            return;
        }
    }
    if (obj->state == 2 && func_06FB50(obj, 0)) {
        obj->state = 0;
        obj->flags |= 0x20U;
        obj->data->meters[obj->data->slot] = 0.0f;
    }
}
