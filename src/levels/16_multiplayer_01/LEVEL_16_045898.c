/* RAC5 role
 * Symbol: func_045898
 * Name: LowerHeightToGround
 * Kind: descriptive
 * Subsystem: Player / Ground
 * Confidence: medium
 * Behavior: Handles a height that has no ground below it. When func_015558
 *   rejects the height, it moves the height 1000 units below the level bottom
 *   value. Otherwise, with flag 8 and an output for the old height, it casts
 *   down from the point and lowers the height to the ground found, or by 1000
 *   units when there is none. Both cases call func_015518 and return 2; in
 *   every other case the function returns 1. The last argument is not read.
 * Evidence: func_015558 compares the height with a lower bound of the
 *   current level, func_01E480 returns the drop distance below a point, and
 *   the ground probe of the player uses this function when it finds no
 *   surface. All callers pass 0 as the last argument. The object handled by
 *   func_015518 is the pointer at 0x59C.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x045898; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x045898 */
typedef struct {
    float x, y, z, w;
} V3;

typedef struct {
    float n[3];
    unsigned short flags;
    char pad[0x12];
} Hit;

typedef struct {
    char pad0[0x30];
    float x;
    float y;
    float z;
    char pad3C[0x560];
    void *key;
} Obj;

extern float D_001DE404;
extern int func_015558(float limit, float *out);
extern void func_015518(void *key);
extern int func_01E480(float f, V3 *a, Hit *b, V3 *c, int d, int e);

int func_045898(Obj *o, float *pf, float *pg, unsigned int flags, int unused)
{
    V3 pos;
    Hit hit;
    V3 res;
    float f0;
    float f1;

    flags = flags & 0xFFFF;
    if (func_015558(*pf, pg) != 0) {
        f0 = *pg;
        goto far;
    }
    if ((flags & 8) != 0 && pg != 0) {
        *pg = *pf;
        pos.x = o->x;
        pos.y = *pf - 9.999999747378752e-06f;
        pos.z = o->z;
        if ((unsigned char)func_01E480(pos.y - D_001DE404, &res, &hit, &pos, 0x68, 0)) {
            f0 = pos.y;
            f1 = res.x;
        } else {
            f0 = pos.y;
far:
            f1 = 1000.0f;
        }
        *pf = f0 - f1;
        func_015518(o->key);
        return 2;
    }
    return 1;
}
