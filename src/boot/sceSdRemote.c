/* RAC5 role
 * Symbol: sceSdRemote
 * Name: sceSdRemote
 * Kind: recovered
 * Subsystem: Sound library / Remote calls
 * Confidence: high
 * Behavior: Sends one command with up to six arguments to the sound driver
 *   on the I/O processor and returns its result. Commands 0x8160 and 0x8170
 *   register interrupt functions and return the one registered before. Other
 *   commands transfer data in one direction, send a batch of commands, or pass
 *   the arguments alone. When the first parameter is 0 the call returns at
 *   once and a registered function runs at its end.
 * Evidence: The boot symbol table names this address and the interrupt
 *   variables. sceSifCallRpc does the transfer. D_01EFE3D8 and D_01EFE3DC are
 *   the end function and its global pointer; the meaning of the single sound
 *   commands is not established here.
 * Scope: SCUS_976.15, BOOT 0x01EC57E8, one placement
 */

/* USA boot 0x01EC57E8, 904 bytes. A call that nobody waits for is sent with
 * the global pointer of its end function, D_01EFE3DC, because sceSifCallRpc
 * stores the current one in the client record.
 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

typedef char *va_list;
#define va_next(list) (((list) += 8), *(int *)((list) - 8))

typedef struct {
    unsigned short reserved0;
    unsigned short count;
    int address;
} SdBatch;

extern int D_01FE1E80[16];
extern int D_01FE1EC0[];
extern void (*D_01EFE3D8)(void *);
extern void *D_01EFE3DC;
extern int _sce_sdr_transIntr0Hdr;
extern int _sce_sdr_transIntr1Hdr;
extern int _sce_sdr_spu2IntrHdr;
extern int _sce_sdr_transIntr0Arg;
extern int _sce_sdr_transIntr1Arg;
extern int _sce_sdr_spu2IntrArg;
extern void *_sce_sdr_transIntr0Gp;
extern void *_sce_sdr_transIntr1Gp;
extern void *_sce_sdr_spu2IntrGp;

extern int sceSifCallRpc(void *client, int command, int mode, void *send, int send_size,
                         void *receive, int receive_size, void (*end)(void *), void *end_argument);

int sceSdRemote(int wait, ...)
{
    va_list list;
    int command;
    int result;
    int previous;
    int mode;
    SdBatch *batch;
    void (*callback)(void *) = 0;
    void *saved = 0;
    int i;

    list = (char *)__builtin_next_arg(wait) - 0x38;
    D_01FE1E80[0] = (int)D_01FE1E80;
    command = va_next(list);
    for (i = 5; i >= 0; i--)
        D_01FE1E80[6 - i] = va_next(list);
    mode = 0;
    if (!wait) {
        mode = 1;
        callback = D_01EFE3D8;
    }

    previous = 0;
    if (command == 0x8160) {
        if (D_01FE1E80[1] == 0) {
            previous = _sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = D_01FE1E80[2];
            _sce_sdr_transIntr0Arg = D_01FE1E80[3];
            _sce_sdr_transIntr0Gp = CpuGetGp();
        } else {
            previous = _sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = D_01FE1E80[2];
            _sce_sdr_transIntr1Arg = D_01FE1E80[3];
            _sce_sdr_transIntr1Gp = CpuGetGp();
        }
    } else if (command == 0x8170) {
        previous = _sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = D_01FE1E80[1];
        _sce_sdr_spu2IntrArg = D_01FE1E80[2];
        _sce_sdr_spu2IntrGp = CpuGetGp();
    }

    result = 0;
    if (command == 0x8130 || command == 0x81A0 || command == 0x81B0) {
        if (callback)
            saved = CpuSwapGp(D_01EFE3DC);
        sceSifCallRpc(D_01FE1EC0, command | D_01FE1E80[1], mode, (void *)D_01FE1E80[2], 0x40,
                      D_01FE1E80, 0x40, callback, (void *)D_01FE1E80[0]);
        if (callback)
            CpuSwapGp(saved);
        result = D_01FE1E80[0];
    } else if (command == 0x8140) {
        if (callback)
            saved = CpuSwapGp(D_01EFE3DC);
        sceSifCallRpc(D_01FE1EC0, D_01FE1E80[1] | 0x8140, mode, D_01FE1E80, 0x40,
                      (void *)D_01FE1E80[2], 0x40, callback, (void *)D_01FE1E80[2]);
        if (callback)
            CpuSwapGp(saved);
    } else if (command == 0x81C0 || command == 0x81D0) {
        void *receive;
        int size;

        batch = (SdBatch *)D_01FE1E80[1];
        batch->count = D_01FE1E80[2];
        if (command == 0x81D0)
            batch->address = D_01FE1E80[5];
        receive = (void *)D_01FE1E80[3];
        size = D_01FE1E80[4];
        if (receive == 0) {
            receive = &result;
            size = 4;
        }
        if (callback)
            saved = CpuSwapGp(D_01EFE3DC);
        sceSifCallRpc(D_01FE1EC0, command, mode, (void *)D_01FE1E80[1], (D_01FE1E80[2] + 1) * 8,
                      receive, size, callback, D_01FE1E80);
        if (callback)
            CpuSwapGp(saved);
        if (D_01FE1E80[3])
            result = *(int *)D_01FE1E80[3];
    } else if (command >= 0x9000 && command <= 0x90F0) {
        if (callback)
            saved = CpuSwapGp(D_01EFE3DC);
        sceSifCallRpc(D_01FE1EC0, command, mode, (void *)D_01FE1E80[1], D_01FE1E80[2],
                      D_01FE1E80, 0x10, callback, D_01FE1E80);
        if (callback)
            CpuSwapGp(saved);
        result = D_01FE1E80[0];
    } else {
        if (callback)
            saved = CpuSwapGp(D_01EFE3DC);
        sceSifCallRpc(D_01FE1EC0, command, mode, D_01FE1E80, 0x40,
                      D_01FE1E80, 0x10, callback, D_01FE1E80);
        if (callback)
            CpuSwapGp(saved);
        result = D_01FE1E80[0];
    }
    if (command == 0x8160 || command == 0x8170)
        result = previous;
    return result;
}
