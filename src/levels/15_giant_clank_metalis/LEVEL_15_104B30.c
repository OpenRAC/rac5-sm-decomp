/* Apply the active effect to each selected sub-slot and clear the others. */
typedef struct Position {
    float x, y, z;
} Position;

typedef struct EffectElement {
    Position position;
    unsigned char reserved[0x24];
} EffectElement;

typedef struct EffectTargets {
    unsigned char reserved[0x60];
    Position positions[8];
} EffectTargets;

typedef struct Obj {
    unsigned char reserved00[0x278];
    EffectElement elements[8];
    unsigned char reserved3F8[0x38];
    EffectTargets *targets;
} Obj;

extern void func_0FE850(Position *element, Position *target, float start, float end);
extern void func_0FE8B8(void *element);

void func_104B30(Obj *object, int mask, float start, float end)
{
    EffectElement *p;
    EffectElement *q;
    int i;

    p = object->elements;
    q = p;
    for (i = 0; i < 8; q++, i++, p++) {
        if (((mask >> i) & 1) != 0) {
            func_0FE850(&q->position, &object->targets->positions[i], start, end);
        } else {
            func_0FE8B8(&p->position);
        }
    }
}
