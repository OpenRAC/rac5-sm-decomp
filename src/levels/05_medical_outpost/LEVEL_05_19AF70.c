/* USA Medical Outpost, [0x19AF70, 0x19AFC8).
 * Pinned GNU EE with -O2 -G0 links 88 exact bytes in isolation.
 * Promotion requires the typed slot registration and dispatcher to
 * reproduce at their accepted placements in the full program gate. */
typedef struct Object {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x64 - 0x46];
    int flags;
} Object;

extern void func_07FE28(Object *);
extern void func_199E90(Object *);
extern int func_199C08(Object *);

void func_19AF70(char *actor, unsigned char state)
{
    Object *object = (Object *)actor;

    func_07FE28(object);
    func_199E90(object);
    object->state = state;
    object->flags = (object->flags & ~8) | 0x20;
    func_199C08(object);
}
