/*
 * USA LEVEL_01.REL:0x1CD008, pinned -O2 -G0.
 * 260/336 linked bytes, 82 differing words,
 * first difference at +0x0.
 * Reopen when evidence can recover the stack center stores and reconcile
 * the existing caller declarations.
 */

typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char pool;
} Link;

typedef struct {
    Vec4 right;
    Vec4 extent;
    Vec4 forward;
    Vec4 position;
    char pad40[0x18];
    Link *link;
} Object;

typedef struct {
    char pad00[0x38];
    int state;
    char pad3C[4];
    Object *attached;
} Container;

typedef struct BeamPool BeamPool;

extern unsigned char D_00398829;
extern const Vec4 D_0022A3F8;
extern BeamPool D_0022F6F8;
extern void func_1CD7D0(Container *container);
extern void func_1CBA40(Object *object);
extern void func_11B348(Vec4 *size, const Vec4 *filter, const Vec4 *right,
                        const Vec4 *extent, const Vec4 *forward);
extern void func_095270(BeamPool *pool, unsigned short *index,
                        Vec4 *from, Vec4 *to, unsigned int flags);

void func_1CD008(Container *container, Object *object)
{
    Vec4 from, to, size;
    Vec4 center;
    Link *link;

    if (D_00398829 == 0)
        return;

    container->state = -1;
    func_1CD7D0(container);
    func_1CBA40(object);
    func_11B348(&size, &D_0022A3F8, &object->right, &object->extent, &object->forward);
    center.x = object->position.x + object->extent.x * -0.5f;
    center.y = object->position.y + object->extent.y * -0.5f;
    center.z = object->position.z + object->extent.z * -0.5f;
    link = object->link;
    to.x = center.x + size.x;
    to.y = center.y + size.y;
    to.z = center.z + size.z;
    from.x = center.x - size.x;
    from.y = center.y - size.y;
    from.z = center.z - size.z;
    link->pool = 0;
    func_095270(&D_0022F6F8, &link->index, &from, &to, 0x181);
}
