/* RAC5 role
 * Symbol: func_1D9510
 * Name: UpdateVendor
 * Kind: descriptive
 * Subsystem: Moby classes / Vendor
 * Confidence: high
 * Behavior: Measures the squared distance from the hero and from a second
 *   character to the vendor. When the hero is within 8 units and the second
 *   character is at least 3 units away, it runs the open animation states;
 *   within 2.5 units it shows prompt text 0x1F6 and, when the button bit
 *   0x1000 of pad 2 is pressed, enters menu state 9. Otherwise it clears a
 *   flag bit and plays the return animation to state 1.
 * Evidence: The function is the update callback registered for the class
 *   vendor. D_0024F950 is the hero record with the position at offset 0x30;
 *   func_000FE0 returns the second character, or null. When that character is
 *   absent its distance stays zero, so the open branch is not taken.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D9510; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D9510 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct VendorData {
    unsigned int state;
    int w04;
    unsigned char b08;
} VendorData;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x18];
    VendorData *data;
    char pad_58[0xC];
    unsigned int pad_bits : 11;
    unsigned int b11 : 1;
} Obj;

typedef struct Hero {
    char pad_00[0x30];
    Vec3 pos;
} Hero;

extern Hero D_0024F950;
extern unsigned char D_0022273C;

extern char *func_000FE0(void);
extern void func_06C4A8(char *o, int flag);
extern int func_06C5E8(char *object);
extern int func_07FF30(char *a0, int a1);
extern void func_07FFB8(Obj *o, float t, unsigned idx);
extern void func_080188(Obj *o, unsigned int idx, float x, int a, int b, float y);
extern int func_08B220(int a);
extern void func_0BAAF0(void *value);
extern void func_0BAB98(void *arg0, void *arg1, void *arg2, void *arg3);
extern int func_0C1C10(int a, int b);
extern void func_0D4A28(unsigned char value);
extern char *func_13E930(int key);

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ float LenSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float DistSq(Vec3 *d, Vec3 *a, Vec3 *b)
{
    Sub(d, a, b);
    return LenSq(d);
}

void func_1D9510(Obj *o)
{
    VendorData *d = o->data;
    float other = 0.0f;
    Hero *hero = &D_0024F950;
    Hero *companion;
    Vec3 to_hero;
    Vec3 to_companion;
    float dist;

    dist = DistSq(&to_hero, &hero->pos, &o->pos);
    companion = (Hero *)func_000FE0();

    if (companion != 0) {
        other = DistSq(&to_companion, &companion->pos, &o->pos);
    }
    if (dist <= 64.0f && other >= 9.0f) {
        if (func_07FF30((char *)o, 0) != 0) {
            switch (d->state) {
            case 1:
                func_07FFB8(o, 0.0f, 0);
                d->state = 0;
                D_0022273C = 1;
                break;
            case 0:
                func_07FFB8(o, 0.0f, 2);
                d->state = 2;
                break;
            case 2:
                break;
            }
        }
        if (dist <= 6.25f) {
            if (D_0022273C != 0) {
                func_0BAAF0(0);
                D_0022273C = 0;
            }
            func_0BAB98(0, func_13E930(0x1F6), 0, 0);
            if (func_08B220(2) & 0x1000) {
                if (func_06C5E8((char *)&D_0024F950) != 0) {
                    func_06C4A8((char *)&D_0024F950, 0);
                }
                func_0D4A28(d->b08 != 0);
                func_0C1C10(9, 0);
            }
        }
    } else if (d->state == 0 || d->state == 2) {
        o->b11 = 0;
        if (d->state == 0) {
            func_07FFB8(o, 0.0f, 1);
        } else {
            func_080188(o, 1, 0.2f, 0, 1, 0.0f);
        }
        d->state = 1;
    }
}
