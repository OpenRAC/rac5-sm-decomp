/* Initialize the two file-service semaphores on first use. */
typedef struct {
    int count;
    int max_count;
    int initial_count;
    int waiting_threads;
    int attributes;
    const char *name;
} SemaphoreParameters;

extern int D_01EFEFE8;
extern int D_01EFEFEC;
extern const char D_01F277C0[];
extern const char D_01F277D0[];
extern int CreateSema(SemaphoreParameters *parameters);

void fs_ensure_ready_01ED4CE0(void)
{
    SemaphoreParameters parameters;
    if (D_01EFEFE8 == -1) {
        parameters.initial_count = 1;
        parameters.max_count = 1;
        parameters.name = D_01F277C0;
        D_01EFEFE8 = CreateSema(&parameters);
        parameters.name = D_01F277D0;
        D_01EFEFEC = CreateSema(&parameters);
    }
}
