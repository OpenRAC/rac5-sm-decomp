/* Create the boot allocation semaphores before the rest of system initialization. */
typedef struct {
    int count;
    int max_count;
    int initial_count;
    int waiting_threads;
    int attributes;
    const char *name;
    unsigned char alignment_space[8];
} SemaphoreParameters;

extern const char D_01F27AB0[];
extern const char D_01F27AC0[];
extern int __malloc_sema;
extern int D_01EFF01C;
extern int CreateSema(SemaphoreParameters *parameters);

void supplement_crt0(void)
{
    SemaphoreParameters allocation;
    SemaphoreParameters secondary;
    allocation.max_count = 1;
    allocation.initial_count = 1;
    allocation.name = D_01F27AB0;
    secondary.max_count = 1;
    secondary.initial_count = 1;
    secondary.name = D_01F27AC0;
    __malloc_sema = CreateSema(&allocation);
    D_01EFF01C = CreateSema(&secondary);
}
