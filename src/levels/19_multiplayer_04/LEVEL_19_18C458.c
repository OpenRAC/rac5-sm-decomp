/* RAC5 role
 * Symbol: func_18C458
 * Name: HandleBotHit
 * Kind: inferred
 * Subsystem: Multiplayer / Bots
 * Confidence: medium
 * Behavior: Damage callback of an object. Hits of kind 10 and 11 shut the
 *   object down and return 3. A hit without a source returns 1. Otherwise an
 *   object below state 5 changes to state 5 and returns 3, and an object in a
 *   later state returns 1.
 * Evidence: func_18CA00 changes the state of the object. The last argument
 *   is the source of the hit and is only tested for zero. The class of the
 *   object is not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x18C458; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x18C458 */
typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;
} Obj;

extern void func_06F9A8(Obj *o, int mode);
extern void func_18CA00(Obj *o, int mode);

int func_18C458(Obj *o, int msg, int a2, int a3, int a4, int flag)
{
    if (msg == 10 || msg == 11) {
        func_06F9A8(o, 1);
        return 3;
    }
    if (flag == 0)
        return 1;
    if (o->b45 < 5) {
        func_18CA00(o, 5);
        return 3;
    }
    return 1;
}
