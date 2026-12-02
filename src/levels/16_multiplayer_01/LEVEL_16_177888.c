/* USA LEVEL_16.REL [0x177888, 0x1778ac).
 * The effect dispatcher supplies the object and player index and tests the
 * integer result. This predicate only needs the first resource's identifier.
 * The pinned GNU EE route links all 36 bytes in isolation. Replay the typed
 * registration caller in the complete module before promotion.
 */
typedef struct {
    char reserved[0x5c];
    int identifier;
} Resource;

typedef struct {
    Resource *first;
} ObjectRecord;

typedef struct {
    char reserved[0x54];
    ObjectRecord *record;
} Obj;

extern int func_1361B0(int identifier);

int func_177888(void *object, int player)
{
    Obj *obj = object;
    return func_1361B0(obj->record->first->identifier);
}
