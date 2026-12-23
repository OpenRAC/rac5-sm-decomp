/* RAC5 role
 * Symbol: func_15C898
 * Name: UpdateCannonCharge
 * Kind: descriptive
 * Subsystem: Multiplayer 3 / Mega cannon
 * Confidence: medium
 * Behavior: Advances the charge of the mega cannon by one frame and stores
 *   the charge divided by 150, the full value, as its display fraction.
 * Evidence: func_15B3C8 fills and limits the charge from the three posts.
 *   LEVEL_18:0x159680, the update of the class MegaCannon, calls this function
 *   with the frame time in one mode of the match. That 150 is the full charge
 *   follows from the limit in func_15B3C8.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15C898; one complete USA placement
 */

/* LEVEL_18.REL:0x15C898 */
typedef struct {
    char pad_00[0x58];
    void *p_58;
} Rec;

typedef struct {
    char pad_00[0x168];
    float f_168;
    char pad_16C[0x0C];
    float f_178;
} Node;

extern void func_15B3C8(Rec *, float);

void func_15C898(Rec *a0, float dt)
{
    Node *n = a0->p_58;

    func_15B3C8(a0, dt);
    n->f_178 = n->f_168 / 150.0f;
}
