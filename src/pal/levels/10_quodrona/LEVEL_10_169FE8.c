/* RAC5 role
 * Symbol: func_169FE8
 * Name: AddSpawnedChild
 * Kind: descriptive
 * Subsystem: Actors / Spawners
 * Confidence: high
 * Behavior: Places a child in the first vacant slot and resets its delay to the
 *   configured interval times 25. Leaves a full set unchanged.
 * Evidence: func_169D10 transfers children here on release. Each of the four slots has a
 *   corresponding timer.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x16B320
 */
typedef struct {
    char   pad[0x38];
    float  f38;
} Node;

typedef struct {
    char  pad[0x54];
    Node *node;
    int  *slots;
} Obj;

void func_169FE8(Obj *o, int v)
{
    Node *n = o->node;
    int *slot = o->slots;
    int i = 0;

    do {
        if (*slot == 0) {
            *slot = v;
            *(float *)(slot + 4) = n->f38 * 25.0f;
            return;
        }
        slot++;
        i++;
    } while (i < 4);
}
