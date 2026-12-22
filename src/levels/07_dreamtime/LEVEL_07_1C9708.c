/* RAC5 role
 * Symbol: func_1C9708
 * Name: UpdateTargetPresenceTimer
 * Kind: descriptive
 * Subsystem: Object update / Timer
 * Confidence: medium
 * Behavior: Counts the object's timer down while a target condition holds
 *   and up to 15 otherwise. Returns 1 when the timer reaches zero or the
 *   global object is already available, and 0 in all other cases.
 * Evidence: With an active second object, func_1C95C0 decides between an
 *   immediate 1 and the countdown. Without one, the countdown runs only when
 *   func_1CA8D8 returns this object. The condition's gameplay meaning needs a
 *   caller.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C9708; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1C9708 */
struct Obj {
    char pad[0x70];
    float f70;
};

static __inline__ float *MinPtr(float *a, float *b)
{
    if (*a < *b)
        return a;
    return b;
}

extern void *func_1C95C0(void);
extern int func_1CA8D8(void);

int func_1C9708(struct Obj *p, unsigned char *q)
{
    float f;
    float t;
    float lim;

    if (q != 0 && q[0x45] != 0) {
        if (func_1C95C0() != 0)
            goto done;
        goto dec;
    }
    if ((struct Obj *)func_1CA8D8() == p) {
dec:
        f = p->f70 - 1.0f;
        p->f70 = f;
        if (f <= 0.0f) {
done:
            return 1;
        }
    } else {
        t = p->f70 + 1.0f;
        lim = 15.0f;
        p->f70 = *MinPtr(&t, &lim);
    }
    return 0;
}
