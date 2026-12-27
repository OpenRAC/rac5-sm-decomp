/* RAC5 role
 * Symbol: func_178E80
 * Name: CheckExpandingContacts
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Drops records older than one and ages survivors by about 0.17143. Tests up
 *   to eight objects per record as the radius grows to 2.5.
 * Evidence: CollectObjectsInSphere uses the updated age. Only objects with type key
 *   0x663778B5 receive the response.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x17A1F0
 */
typedef struct {
    float x;
    float y;
    float z;
    float age;
} Rec;

typedef struct Node Node;
struct Node {
    Node *next;
    int pad4;
    int pad8;
    Rec *recs;
    int count;
};

typedef struct {
    char pad0[8];
    Node *head;
} Owner;

typedef struct {
    char pad0[0x24];
    unsigned int kind;
} Type;

typedef struct {
    char pad0[0x40];
    Type *type;
} Hit;

extern int func_01BA68(Hit **out, int cap, Rec *r, int a, int b, int c, int d, float x);
extern void func_17A6D8(Hit *h);
extern float fabsf(float x);

void func_178E80(Owner *ow)
{
    Node *node;
    Rec *r;
    Rec *end;
    Node *node2;
    Rec *r2;
    Rec *end2;
    Rec *next;
    Hit *buf[8];
    Hit **p;
    Hit **pe;
    float age;

    for (node = ow->head; node != 0; node = node->next) {
        r = node->recs;
        end = r + node->count;
        do {
            if (1.0f < r->age) {
                end--;
                *r = *end;
            } else {
                r->age = r->age + 0.17142856f;
                r++;
            }
        } while (r != end);
        node->count = end - node->recs;
    }
    for (node2 = ow->head; node2 != 0; node2 = node2->next) {
        r2 = node2->recs;
        end2 = r2 + node2->count;
        for (; r2 != end2; r2++) {
            age = r2->age;
            pe = buf + func_01BA68(buf, 8, r2, 0x1C7F, 0x1411, 0x10, 0, ((age + 1.0f) - fabsf(1.0f - age)) * 0.5f * 2.5f);
            for (p = buf; p != pe; p++) {
                if ((*p)->type->kind == 0x663778B5) {
                    func_17A6D8(*p);
                }
            }
        }
    }
}
