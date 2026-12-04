/* Builds a four-word particle key and returns its cached index. */
extern void func_07A808(unsigned int *record, unsigned int first, unsigned int second,
                       int third, int fourth, int fifth, unsigned int sixth);
extern int func_07A9E0(const void *record);

/* The renderer supplies a context argument that this callback leaves unused. */
extern int func_121A80(void *vertex_buffer, int capacity, void *list_head,
                       void *render_context);

int func_121CF0(unsigned int key)
{
    unsigned int record[4];

    func_07A808(record, (key & ~0x3Cu) | 0x27u, (unsigned int)func_121A80,
                20, 0, -1, 0);
    return func_07A9E0(record);
}
