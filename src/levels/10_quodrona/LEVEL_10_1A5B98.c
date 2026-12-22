/* RAC5 role
 * Symbol: func_1A5B98
 * Name: UpdateTrailEntries
 * Kind: inferred
 * Subsystem: Effects / Trail
 * Confidence: medium
 * Behavior: Multiplies the object matrix by the matrix stored in its state
 *   record while keeping the object position, then visits ten trail entries.
 *   Each entry has its scale value raised by about 0.233 up to 1, receives the
 *   object position, and gets its local vector multiplied by that scale and
 *   passed with the object matrix to the transform helper.
 * Evidence: func_123238 takes two matrices and an output matrix, and
 *   func_123D68 multiplies a vector by a matrix into the entry field at 0x0C.
 *   The saved position is written back after the matrix product. What the ten
 *   entries draw is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A5B98; one complete USA placement
 */

/* LEVEL_10.REL:0x1A5B98 */
struct Ent1A5B98 {
    float pos_00[3];
    char sub_0C[0x0C];
    float vec_18[4];
    char pad_28[0x5C];
};
struct P1A5B98 {
    char pad_00[0x60];
    struct Ent1A5B98 e_60[10];
};
struct Obj1A5B98 {
    char pad_00[0x30];
    float pos_30[4];
    char pad_40[0x18];
    struct P1A5B98 *p_58;
};

void func_123238(struct Obj1A5B98 *a, struct Obj1A5B98 *b, void *p);
void func_123D68(char *sub, struct Obj1A5B98 *o, float *v);

static __inline__ void vcopy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ void vcopy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_1A5B98(struct Obj1A5B98 *o)
{
    float save[4];
    float v[3];
    struct P1A5B98 *p;
    struct Ent1A5B98 *e;
    char *sub;
    float *a;
    float f;
    int i;

    p = o->p_58;
    vcopy4(save, o->pos_30);
    func_123238(o, o, (char *)p + 0x52C);
    vcopy4(o->pos_30, save);
    for (i = 0; i < 10; i++) {
        e = &p->e_60[i];
        sub = e->sub_0C;
        a = e->vec_18;
        a[3] = a[3] + 0.23333334922790527f;
        if (a[3] > 1.0f) {
            a[3] = 1.0f;
        }
        f = a[3];
        vcopy3(e->pos_00, o->pos_30);
        v[0] = f * a[0];
        v[1] = f * a[1];
        v[2] = f * a[2];
        func_123D68(sub, o, v);
    }
}
