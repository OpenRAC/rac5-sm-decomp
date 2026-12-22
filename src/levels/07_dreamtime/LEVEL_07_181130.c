/* RAC5 role
 * Symbol: func_181130
 * Name: StartFlyingCarImpact
 * Kind: inferred
 * Subsystem: Dreamtime / Flying car
 * Confidence: medium
 * Behavior: Starts the impact effect of a flying car. It copies the
 *   transform of the object, puts the stored offset of the car through it to
 *   get the position, scales nine sizes of a copied effect template by the
 *   factor of the car and starts the effect. It then removes the object and
 *   returns 3. Only the object is read; the six further arguments have the
 *   order of a damage call.
 * Evidence: func_128E80 transforms the point, func_0734A0 takes the matrix,
 *   the template and the record D_00223F30, and func_07E7F0 releases an
 *   object. FlyingCar::update at LEVEL_07:0x180660 calls it with the numbers 1
 *   and 3, position, forward axis, the car itself and 1.0 when the impact flag
 *   is set. The names of the unread arguments follow that call.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x181130; one complete USA placement
 */

/* LEVEL_07.REL:0x181130 */
typedef struct {
    char pad0[0x78];
    char mat[1];
} Sub;

typedef struct {
    float m[16];
    char pad0[0x14];
    float *sub;
} Obj;

typedef struct {
    float f[40];
} Big;

extern Big D_0024F650;
extern char D_00223F30[];
extern void func_128E80(float *pos, Obj *obj, char *mat);
extern void func_0734A0(float *m, Big *b, char *g);
extern void func_07E7F0(Obj *obj, int n);

int func_181130(Obj *obj, int kind, int type, void *position, void *direction, void *source, float damage)
{
    float m[16];
    Big b;
    char *s = (char *)obj->sub;

    m[8] = obj->m[8];
    m[9] = obj->m[9];
    m[10] = obj->m[10];
    m[11] = obj->m[11];
    m[0] = obj->m[0];
    m[1] = obj->m[1];
    m[2] = obj->m[2];
    m[3] = obj->m[3];
    m[4] = obj->m[4];
    m[5] = obj->m[5];
    m[6] = obj->m[6];
    m[7] = obj->m[7];
    m[12] = obj->m[12];
    m[13] = obj->m[13];
    m[14] = obj->m[14];
    m[15] = obj->m[15];
    func_128E80(&obj->m[12], obj, s + 0x78);
    b = D_0024F650;
    b.f[3] *= *(float *)(s + 0x84);
    b.f[2] *= *(float *)(s + 0x84);
    b.f[12] *= *(float *)(s + 0x84);
    b.f[11] *= *(float *)(s + 0x84);
    b.f[33] *= *(float *)(s + 0x84);
    b.f[27] *= *(float *)(s + 0x84);
    b.f[20] *= *(float *)(s + 0x84);
    b.f[21] *= *(float *)(s + 0x84);
    func_0734A0(m, &b, D_00223F30);
    func_07E7F0(obj, 1);
    return 3;
}
