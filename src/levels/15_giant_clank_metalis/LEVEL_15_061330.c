/* RAC5 role
 * Symbol: func_061330
 * Name: SpawnPooledObject
 * Kind: descriptive
 * Subsystem: Moby / Object pools
 * Confidence: high
 * Behavior: Looks up a model id in the model list of an object pool, then
 *   searches the pool for a free object that has a class. When the model has
 *   its own data the object must already hold that model, otherwise any free
 *   object will do. It stores the model index in the object, initialises it
 *   from the source object with the slot number and returns it. It returns 0
 *   when the model or a free object is missing or the initialisation fails.
 * Evidence: func_061170 copies the source object, binds the class and runs
 *   its init hook. The pool keeps the objects at 0x0C, their count at 0x30,
 *   the models at 0x04 and the model count at 0x3C. An object counts as free
 *   when the low three bits of its flags are clear.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x061330, LEVEL_21.REL + 0x061330; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x061330 */
typedef struct Model {
    char pad00[8];
    void *data;
    char pad0C[0x14];
    unsigned int id;
    char pad24[0x10];
} Model;

typedef struct Obj {
    char pad00[0x40];
    void *cls;
    unsigned char model;
    char pad45[0x1F];
    int flags;
    char pad68[0x18];
} Obj;

typedef struct Pool {
    char pad00[4];
    Model *models;
    char pad08[4];
    Obj *objects;
    char pad10[0x20];
    int count;
    char pad34[8];
    unsigned char model_count;
} Pool;

extern int func_061170(Obj *o, Obj *src, int slot);

Obj *func_061330(Pool *pool, unsigned int id, Obj *src, int slot)
{
    int any = 1;
    unsigned int index = 0;
    Obj *end = pool->objects + pool->count;
    Obj *o;

    if (pool->model_count) {
        unsigned int count = pool->model_count;
        Model *models = pool->models;

        for (; index < count; index++) {
            if (models[index].id == id) {
                any = models[index].data == 0;
                break;
            }
        }
        if (index == count)
            return 0;
    }
    for (o = pool->objects; o != end; o++) {
        if ((o->flags & 7) == 0 && o->cls && (any || o->model == index)) {
            o->model = index;
            if (func_061170(o, src, slot))
                return o;
            break;
        }
    }
    return 0;
}
