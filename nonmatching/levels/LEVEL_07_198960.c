/* USA LEVEL_07.REL:0x198960 (156 bytes), representative placement.
 * Pinned compiler and GNU EE assembler: 156/156 linked bytes,
 * 7 differing words, first at +0x30. No matching credit.
 * The matrix call uses the accepted vector and matrix pointer contract.
 * Reopen with the scheduling of the X and Z loads and temporary stores
 * before the matrix multiply.
 */

struct V198960 {
    float x;
    float y;
    float z;
};

struct S198960 {
    char pad00[0x30];
    struct V198960 position;
};

extern void *memset(void *d, int c, unsigned int n);
struct Matrix3;
extern void func_128C10(struct V198960 *out, const struct Matrix3 *matrix, const struct V198960 *in);
extern const struct Matrix3 D_0021CFB0;

void func_198960(struct S198960 *s, struct V198960 *o)
{
    struct V198960 t;
    struct V198960 *s2;

    s2 = &s->position;
    memset(&t, 0, 12);
    t.z = o->z - s2->z;
    t.x = o->x - s2->x;
    func_128C10(&t, &D_0021CFB0, &t);
    o->x = s2->x + t.x;
    o->z = s2->z + t.z;
}
