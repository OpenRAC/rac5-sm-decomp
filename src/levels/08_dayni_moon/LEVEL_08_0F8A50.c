/* Forward the span and its matrix to the record transform. */
struct Node;
typedef struct { float m[16]; } Mat4;

extern void func_0F5B40(struct Node *node, Mat4 *matrix);

void func_0F8A50(struct Node *node, Mat4 *matrix)
{
    func_0F5B40(node, matrix);
}
