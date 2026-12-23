/* RAC5 role
 * Symbol: func_13A2B0
 * Name: OpenModCrate
 * Kind: inferred
 * Subsystem: Multiplayer / Crates
 * Confidence: low
 * Behavior: Breaks a crate and leaves its content. Unless the call is silent
 *   it throws the pieces of preset 5 and starts the break sound and particles.
 *   It then creates the content object at the place of the crate, 0.2 higher,
 *   hides the crate and links the two. Returns 1, or 0 when no object could be
 *   created.
 * Evidence: func_1378F0 throws the effects of a preset, func_183B88 plays a
 *   sound with particles, func_18F2A8 creates an object by its class key
 *   0x16CFACDC and func_13A378 sets the hidden flags and stores the link. The
 *   function lies between the callbacks of the class CrateMod; which content
 *   the key stands for is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x13A2B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x13A2B0 */
extern void func_1378F0(void *s, int a, int b);
extern void func_183B88(void *s);
extern void *func_18F2A8(unsigned int a, unsigned int b, void *c);
extern void func_13A378(void *s, void *p, void *r);
extern char D_001CE200[];

int func_13A2B0(char *s, char *p, int flag)
{
    char *r;
    float *src;
    float *dst;

    if (flag == 0) {
        func_1378F0(s, 5, 0);
        func_183B88(s);
    }
    r = (char *) func_18F2A8(0x16CFACDC, 0x16CFACDC, D_001CE200);
    if (r == 0) {
        return 0;
    }
    src = (float *)(s + 0x30);
    dst = (float *)(r + 0x30);
    dst[0] = *(float *)(s + 0x30);
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    *(float *)(r + 0x34) = *(float *)(r + 0x34) + 0.2f;
    func_13A378(s, p, r);
    return 1;
}
