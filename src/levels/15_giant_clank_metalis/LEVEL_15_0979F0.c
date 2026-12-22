/* RAC5 role
 * Symbol: func_0979F0
 * Name: UpdateFadingElement
 * Kind: inferred
 * Subsystem: Menu / Animation
 * Confidence: medium
 * Behavior: Updates a fading menu element: makes the requested state
 *   current, then steps its fade or its delay.
 * Evidence: Its case tables have 21 entries. The meaning of the single
 *   values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0979F0, LEVEL_21.REL + 0x0979F0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0979F0 */
struct Element {
    unsigned int state;
    int previous;
    unsigned int request;
    unsigned int next;
    int locked;
    char pad14[8];
    unsigned short alpha;
    char pad1E[2];
    int delay;
    float fadeIn;
    float fadeOut;
    float amount;
    unsigned short fullAlpha;
};

extern void func_0974D8(struct Element *element);

void func_0979F0(struct Element *element)
{
    switch (element->request) {
    case 2:
        if (element->locked != 0) {
            element->next = 6;
        } else {
            if (element->state == 4) {
                element->amount = 0.0f;
            }
            element->next = 3;
        }
        break;
    case 6:
        element->next = 4;
        break;
    case 4:
        element->next = 5;
        break;
    case 9:
        element->next = element->previous;
        break;
    case 8:
        element->previous = element->state;
        break;
    case 3:
    case 5:
    case 7:
    default:
        element->next = element->request;
        break;
    case 0:
    case 1:
        break;
    }
    element->state = element->next;
    element->request = 0;
    switch (element->state) {
    case 0:
        element->next = 1;
        break;
    case 1:
    case 10:
        func_0974D8(element);
        element->next = 4;
        break;
    case 2:
        element->delay--;
        if (element->delay < 0) {
            element->next = 5;
            element->amount = 1.0f;
        }
        break;
    case 3:
    case 5:
        element->amount += element->state == 3 ? element->fadeIn : element->fadeOut;
        if (element->amount > 1.0f || element->amount < 0.0f) {
            if (element->state == 3) {
                element->next = 2;
            } else {
                element->next = 4;
            }
        } else {
            element->alpha = element->fullAlpha * element->amount;
        }
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    if (element->locked != 0) {
        element->locked = 0;
    }
}
