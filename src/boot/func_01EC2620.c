/*
 * USA boot [0x01EC2620, 0x01EC2704), followed by four alignment bytes.
 * The isolated SN link reproduces all 228 bytes with sdk991111 -O2 -G0
 * and ee-sdk. Complete boot qualification is pending.
 * The boot linker names the entry cmd_sem_init. A missing command semaphore
 * triggers all four creations, including when an earlier creation fails.
 */
struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern volatile int _sceCd_rcmd_semid;
extern volatile int D_01EFC720;
extern volatile int D_01EFC734;
extern const char D_01F26360[];
extern const char D_01F26370[];
extern const char D_01F26380[];
extern const char D_01F26390[];
extern int CreateSema(struct SemaParam *parameters);

void func_01EC2620(void)
{
    struct SemaParam parameters;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        parameters.init_count = 1;
        parameters.option = (unsigned int)D_01F26360;
        parameters.max_count = 1;
        _sceCd_ncmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_01F26370;
        _sceCd_scmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_01F26380;
        _sceCd_rcmd_semid = CreateSema(&parameters);

        parameters.option = (unsigned int)D_01F26390;
        parameters.init_count = 0;
        D_01EFC720 = CreateSema(&parameters);
        D_01EFC734 = 0;
    }
}
