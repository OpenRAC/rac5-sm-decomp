/* RAC5 role
 * Symbol: func_19A6A0
 * Name: TreehouseTurretPickup::activate
 * Kind: recovered
 * Subsystem: Objects / Turret pickup
 * Confidence: high
 * Behavior: Activates the turret pickup of the treehouse. It gives the two
 *   tracks of its state record random start values from the settings
 *   D_001D75A0 and scales the three axes of the object by 1.3. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of TreehouseTurretPickup. func_0FC8B8 fills one start
 *   record and the given number of tracks with random values.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x19A6A0; one complete USA placement
 */

/* LEVEL_24.REL:0x19A6A0 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Obj {
    V3 a;
    float pad0C;
    V3 b;
    float pad1C;
    V3 c;
    char pad2C[0x58 - 0x2C];
    void *link;
} Obj;

extern char D_001D75A0[];
extern void func_0FC8B8(void *link, char *table, int mode);

static __inline__ void Scale3(V3 *v, float s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

int func_19A6A0(Obj *o)
{
    func_0FC8B8(o->link, D_001D75A0, 2);
    Scale3(&o->a, 1.2999999523162842f);
    Scale3(&o->b, 1.2999999523162842f);
    Scale3(&o->c, 1.2999999523162842f);
    return 1;
}
