/* RAC5 role
 * Symbol: sceCdInit
 * Name: sceCdInit
 * Kind: recovered
 * Subsystem: CD / Initialization
 * Confidence: high
 * Behavior: Starts or ends the disc library. It returns 0 at once while
 *   sceCdSyncS reports a running command. Otherwise it resets the command
 *   state, binds the initialization server on the I/O processor and sends it
 *   the mode, then checks the two module versions. Mode 5 ends the callback
 *   system, every other mode creates the semaphores and starts it. Returns 0
 *   when the mode cannot be sent, 1 on success and 2 for old modules.
 * Evidence: The boot symbol table names this address. sceSifBindRpc uses
 *   server number 0x80000592, and func_01EC2708 and func_01EC2800 end and
 *   start the callback system.
 * Scope: SCUS_976.15, BOOT 0x01EC2CE0, one placement
 */

/* USA boot 0x01EC2CE0, 744 bytes. Other threads and the callbacks of the
 * library read and write the state words too, so some of them are volatile.
 */
struct CdRpcClient {
    unsigned char reserved[0x24];
    int server;
};

extern struct CdRpcClient D_01FDDE68;
extern int D_01FDDEC0;
extern int D_01EFD900[4];
extern int SCE_CD_debug;
extern volatile int D_01EFC720;
extern volatile int D_01EFC724;
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern int _sceCd_CdInit_ON;
extern int D_01EFC748;
extern int D_01EFC74C;
extern int D_01EFC73C;
extern int D_01EFC754;
extern int D_01EFC750;
extern volatile int _sceCd_ee_read_mode;
extern int D_01EFC75C;
extern int D_01EFC758;
extern const char D_01F264B8[];
extern const char D_01F264D8[];

extern int sceCdSyncS(int);
extern void sceSifInitRpc(unsigned int mode);
extern int sceSifBindRpc(void *, unsigned int, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void sceSifWriteBackDCache(void *address, int bytes);
extern void scePrintf(const char *, ...);
extern void func_01EC2708(void);
extern void cmd_sem_init(void);
extern int func_01EC2800(void);

int sceCdInit(int mode)
{
    int result;
    int spin;
    int status;
    int minimum;
    int cdvdman;
    int cdvdfsv;
    int *reply;

    if (sceCdSyncS(1) != 0)
        return 0;
    sceSifInitRpc(0);
    {
        /* FAKEMATCH: names $sp, whose first word is the operand of the two barriers below and costs neither a register nor a stack slot */
        register volatile int *stack __asm__("$29");
        int count;

        D_01EFC724 = 1;
        count = D_01EFC75C;
        D_01EFC748 = -1;
        D_01EFC74C = -1;
        D_01EFC73C = -1;
        count++;
        D_01EFC754 = -1;
        /* FAKEMATCH: empty barrier that keeps the pairs of the scheduler even together with the next one; without it 17 of 186 words differ */
        __asm__("" : "=m"(*stack));
        /* FAKEMATCH: empty barrier that clobbers $t0 only here, so the next address gets $t1 and that of the read mode $t0; without it 22 of 186 words differ */
        __asm__("" : "=m"(*stack) : : "$8");
        D_01EFC750 = -1;
        _sceCd_ee_read_mode = 0;
        D_01EFC75C = count;
        D_01EFC758 = -1;
    }

    for (;;) {
        if ((result = sceSifBindRpc(&D_01FDDE68, 0x80000592, 0)) < 0) {
            if (SCE_CD_debug > 0)
                scePrintf(D_01F264B8, result, D_01EFC75C);
            for (spin = 0x100000; spin != -1; spin--) {
            }
            continue;
        }
        if (D_01FDDE68.server != 0) {
            D_01FDDEC0 = mode;
            D_01EFC758 = 0;
            reply = D_01EFD900;
            sceSifWriteBackDCache(&D_01FDDEC0, 4);
            if (sceSifCallRpc(&D_01FDDE68, 0, 0, &D_01FDDEC0, 4, reply, 0x10, 0, 0) < 0) {
                D_01EFC724 = 0;
                return 0;
            }
            goto bound;
        }
        for (spin = 0x100000; spin != -1; spin--) {
        }
    }
bound:
    cdvdman = *(int *)((unsigned int)&reply[1] | 0x20000000);
    cdvdfsv = *(int *)((unsigned int)&reply[2] | 0x20000000);
    minimum = *(int *)((unsigned int)&reply[3] | 0x20000000);
    status = 1;
    if (minimum != 0xFF) {
        if (minimum == 0xFE)
            SCE_CD_debug = 1;
        else if (cdvdman / 256 < 2 || cdvdfsv / 256 < 2)
            status = 2;
    }
    D_01EFC724 = 0;

    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0)
            scePrintf(D_01F264D8);
        func_01EC2708();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        D_01EFC720 = -1;
        _sceCd_CdInit_ON = 0;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        func_01EC2800();
        _sceCd_CdInit_ON = 1;
        break;
    }
    return status;
}
