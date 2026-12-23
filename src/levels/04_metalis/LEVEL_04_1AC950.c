/* RAC5 role
 * Symbol: func_1AC950
 * Name: UpdateShipIntro
 * Kind: descriptive
 * Subsystem: Player / Ship sequence
 * Confidence: medium
 * Behavior: Runs the movement at the start of the ship sequence. It hides
 *   the player and keeps its transform on that of the ship. When the animation
 *   of the ship has ended, or a skip was requested, kind 1 goes on to phase 6;
 *   kind 2 restarts the time, places the camera path and goes on to phase 3,
 *   or 4 after a skip. The frame time is not read.
 * Evidence: func_03DAE8 switches the player object off, func_04D8C8 copies a
 *   transform into the player, func_07FF30 tells whether an animation has
 *   ended and func_07FFB8 starts one. LEVEL_01:0x1A0298, the update of the
 *   ship animation, calls it for one of its phases. The names of the phases
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1AC950; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1AC950 */
typedef struct {
    char pad0[0x10];
    int w10;
} Own;
typedef struct {
    char pad0[0x109];
    unsigned char b109;
} Aux;
typedef struct {
    char pad0[0x45];
    unsigned char b45;
    unsigned char b46;
    char pad47[0x29];
    float f70;
    char pad74[0xC0];
    Own *p54;
} Obj;
extern char D_0024F950[];
extern void func_03DAE8(char *a, int b);
extern void func_04D8C8(char *a, int b);
extern int func_07FF30(char *a0, int a1);
extern void func_07FFB8(int a, int b, float c);
extern void func_1AE940(Obj *o);
extern void func_1ACA30(int a);

void func_1AC950(Obj *o, float step)
{
    Own *own = *(Own **)((char *)o + 0x54);
    Aux *aux = *(Aux **)((char *)o + 0x58);
    func_03DAE8(D_0024F950, 0);
    func_04D8C8(D_0024F950, own->w10);
    if (func_07FF30((char *)own->w10, 0) != 0 || aux->b109 != 0) {
        switch (o->b45) {
        case 1:
            o->b46 = 6;
            break;
        case 2:
            o->f70 = 0;
            func_1AE940(o);
            if (aux->b109 == 0)
                o->b46 = 3;
            else
                o->b46 = 4;
            break;
        }
        func_07FFB8(own->w10, 0, 0.0f);
    }
    func_1ACA30(0);
}
