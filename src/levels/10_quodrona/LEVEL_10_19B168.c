/* RAC5 role
 * Symbol: func_19B168
 * Name: OttoChase::deactivate
 * Kind: recovered
 * Subsystem: Quodrona / Otto chase
 * Confidence: high
 * Behavior: Deactivates the chase with Otto. It takes the collision node out
 *   of its list, removes the helper object and forgets it, and restores the
 *   normal camera callback when the chase camera is still active.
 * Evidence: The class table of the module names this function as the
 *   deactivate callback of OttoChase. func_07CCA0 removes an object,
 *   func_000E18 installs a camera callback in a slot and func_002DB8 is the
 *   callback of the normal camera. That the tested byte means an active camera
 *   follows from this call.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19B168; one complete USA placement
 */

/* LEVEL_10.REL:0x19B168 */
typedef struct Link {
    struct Link *next;
    char pad_04[0x10];
    struct Link *prev;
} Link;

typedef struct {
    char pad_00[0x98];
    unsigned char active;
    char pad_99[0x0F];
    Link node;
    char pad_c0[4];
    char *handle;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *rec;
} Obj;

extern void func_07CCA0(char *handle, int flag);
extern void func_000E18(int index, int first, int second);
extern void *func_002DB8(float *horizontal, float *vertical, int slot, int player);

void func_19B168(Obj *o)
{
    Rec *rec = o->rec;
    Link *v = &rec->node;
    Link *p = v->prev;
    Link *q;

    if (p != 0) {
        p->next = v->next;
        q = v->next;
        if (q == 0) {
            v->prev = 0;
        } else {
            q->prev = v->prev;
            v->prev = 0;
        }
    }
    if (rec->handle != 0) {
        func_07CCA0(rec->handle, 1);
        rec->handle = 0;
    }
    if (rec->active != 0) {
        func_000E18(0, (int)func_002DB8, 0);
    }
}
