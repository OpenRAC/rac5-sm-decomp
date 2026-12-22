/* RAC5 role
 * Symbol: func_17AA50
 * Name: Splash_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Splash effect
 * Confidence: high
 * Behavior: Per-frame update of a splash in state 0. Follows the linked
 *   position when there is one, steps the size and the opacity, and lowers the
 *   opacity rate. When the opacity reaches zero it changes to state 1 and
 *   shuts the object down unless it is kept; otherwise it queues its draw
 *   function.
 * Evidence: The class table names this callback Splash::update. func_073790
 *   appends a draw record with the function func_17B048. Which value is the
 *   size and which the opacity follows from the end test.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17AA50; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x17AA50 */
typedef struct St { float f0; float f4; float f8; float fC; void *w10; char pad14[6]; unsigned char b1A; } St;
typedef struct Obj { char pad00[0x30]; float pos[3]; char pad3C[9]; unsigned char b45; char pad46[0xE]; St *f54; } Obj;
extern void func_17B048(void *o);
extern void func_06F940(char *a0, int a1);
extern int func_073790(void *argument, void (*callback)(void *), unsigned int key);
static __inline__ void Copy3(float *d, float *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
void func_17AA50(Obj *o)
{
    St *s;
    if (o->b45 != 0) return;
    s = o->f54;
    if (s->w10 != 0) Copy3(o->pos, (float *)s->w10);
    s->f4 += s->fC;
    s->f0 += s->f8;
    if (s->f4 <= 0.0f) {
        o->b45 = 1;
        if (s->b1A == 0) func_06F940((char *)o, 1);
        return;
    }
    s->fC -= 0.016666668f;
    func_073790(o, func_17B048, 1);
}
