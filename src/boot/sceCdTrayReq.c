/* RAC5 role
 * Symbol: sceCdTrayReq
 * Name: sceCdTrayReq
 * Kind: recovered
 * Subsystem: CD / Commands
 * Confidence: high
 * Behavior: Sends a tray request to the I/O processor. Stores the tray counter
 *   when the caller asks for it and returns the command result, or -1 when the
 *   command interface is busy or the call fails. Releases the command
 *   semaphore.
 * Evidence: The boot symbol table names this address. _sceCd_scmd_prechk checks
 *   command 26 and sceSifCallRpc sends function 5. The two reply words are
 *   read through the uncached address of _sceCd_scmdrdata.
 * Scope: SCUS_976.15, BOOT 0x01EC3988, one placement
 */

/* USA boot 0x01EC3988, 236 bytes. The semaphore id is volatile, as in the
 * accepted src/boot/func_01EC2620.c and src/boot/sceCdDiskReady_old.c.
 */
extern int _sceCd_scmd_prechk(int command);
extern int sceSifCallRpc(void *client, int function, int mode, void *send,
                        int send_size, void *receive, int receive_size,
                        void (*end_function)(void *), void *end_parameter);
extern void sceSifWriteBackDCache(void *start, int size);
extern int SignalSema(int id);
extern int _sceCd_cd_scmd[];
extern volatile int _sceCd_scmd_semid;
extern int _sceCd_scmdsdata[];
extern int _sceCd_scmdrdata[];

int sceCdTrayReq(int request, unsigned int *tray_count)
{
    int result;
    int *send = _sceCd_scmdsdata;

    if (_sceCd_scmd_prechk(26) == 0)
        return -1;

    _sceCd_scmdsdata[0] = request;
    sceSifWriteBackDCache(send, 4);
    if (sceSifCallRpc(_sceCd_cd_scmd, 5, 0, send, 4,
                      _sceCd_scmdrdata, 8, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }

    if (tray_count != 0)
        *tray_count = *(const unsigned int *)
            ((unsigned int)(_sceCd_scmdrdata + 1) | 0x20000000);
    result = *(const unsigned int *)
        ((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
