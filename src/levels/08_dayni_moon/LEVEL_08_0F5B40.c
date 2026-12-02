/* Transform the positions and directions in each linked record span. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct { float m[16]; } Mat4;
typedef struct { float m[3][4]; } Mat3;
typedef struct { float v[3]; } Direction3;

typedef struct {
    unsigned char pad_00[4];
    Vec3 position;
    Direction3 direction;
    unsigned char pad_1C[8];
} Record;

typedef struct Node {
    unsigned char pad_00[4];
    struct Node *next;
    Record *records;
    unsigned short first;
    unsigned short count;
} Node;

extern void func_137108(Vec3 *dst, Mat4 *transform, Vec3 *src);
extern void func_136FD0(Direction3 *dst, Mat3 *transform, Direction3 *src);

void func_0F5B40(Node *head, Mat4 *transform)
{
    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Record *record = node->records + node->first;
        Record *end = record + node->count;

        do {
            func_137108(&record->position, transform, &record->position);
            func_136FD0(&record->direction, (Mat3 *)transform, &record->direction);
            record++;
        } while (record != end);
    }
}
