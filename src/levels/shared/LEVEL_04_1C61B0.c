/* RAC5 role
 * Symbol: func_1C61B0
 * Name: SetStateColor
 * Kind: descriptive
 * Subsystem: Moby / State colors
 * Confidence: high
 * Behavior: Writes the color of a state from 0 to 5 into the nested record
 *   of an object and stores a copy with a lower opacity in the object. Other
 *   states change nothing.
 * Evidence: Each case stores one 32-bit color with the alpha value 0xCC, and
 *   the copy is masked with 0xAAFFFFFF, which changes only the upper byte from
 *   0xCC to 0x88. The state change function of the same object calls this one
 *   with the new state. What the color is used for is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C61B0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C61B0 */
typedef struct {
    char pad_00[0x24];
    unsigned int v_24;
} Sub;

typedef struct {
    char pad_00[0x58];
    Sub *sub_58;
    char pad_5C[0x10];
    unsigned int out_6C;
} Obj;

void func_1C61B0(Obj *o, int sel)
{
    Sub *s;

    s = o->sub_58;
    switch (sel & 0xFF) {
    case 0:
        s->v_24 = 0xCC00FF00;
        break;
    case 1:
        s->v_24 = 0xCC0077FF;
        break;
    case 2:
        s->v_24 = 0xCCFFFFFF;
        break;
    case 3:
        s->v_24 = 0xCCFFFF00;
        break;
    case 4:
        s->v_24 = 0xCCFF00FF;
        break;
    case 5:
        s->v_24 = 0xCCFF0000;
        break;
    default:
        return;
    }
    o->out_6C = s->v_24 & 0xAAFFFFFF;
}
