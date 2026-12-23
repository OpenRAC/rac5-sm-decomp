/* RAC5 role
 * Symbol: sceCdRead
 * Name: sceCdRead
 * Kind: recovered
 * Subsystem: CD / Commands
 * Confidence: high
 * Behavior: Starts reading sectors from the disc into a main memory buffer.
 *   Refuses while the drive is not ready or the command interface is busy,
 *   fills the request with the sector, the count, the buffer and the read
 *   mode, writes the caches back and sends the request without waiting.
 *   Returns 1 when the read has started and 0 otherwise.
 * Evidence: The boot symbol table names this address. sceSifCallRpc sends
 *   function 1 with _sceCd_cd_read_intr as its completion callback; the sector
 *   size 2048, 2328 or 2340 comes from the third mode byte.
 * Scope: SCUS_976.15, BOOT 0x01EC3400, one placement
 */

/* USA boot 0x01EC3400, 480 bytes. Ported from OpenRAC/rac2-decomp
 * src/core/001253A8.c. The callback number and the busy word are volatile
 * because the interrupt function _sceCd_cd_callback changes them. The read mode
 * and the semaphore number are volatile because library calls of any thread set
 * them.
 */
extern volatile int _sceCd_ee_read_mode;
extern int SCE_CD_debug;
extern volatile int sceCdCbfunc_num;
extern volatile int _sceCd_c_cb_sem;
extern volatile int _sceCd_ncmd_semid;
extern int _sceCd_Read_cur_pos;
extern char _sceCd_ncmdsdata[];
extern char _sceCd_rd_intr_data[];
extern char _sceCd_cd_ncmd[];
extern const char STR_cdread_cmd_01F26550[];
extern const char STR_cdread_end_01F26568[];
extern int sceCdNcmdDiskReady(void);
extern int _sceCd_ncmd_prechk(int);
extern void sceSifWriteBackDCache(void *start, int size);
extern void scePrintf(const char *format, ...);
extern void _sceCd_cd_read_intr(void *);
extern int sceSifCallRpc(void *client, int function, int mode, void *send,
                         int send_size, void *receive, int receive_size,
                         void (*end_function)(void *), void *end_parameter);
extern int SignalSema(int);

int sceCdRead(int lba, int sectors, void *buf, unsigned char *mode)
{
    char *req = _sceCd_ncmdsdata;
    int byte_count;

    if ((_sceCd_ee_read_mode & 1) == 0) {
        if (sceCdNcmdDiskReady() == 6)
            return 0;
    }
    if (_sceCd_ncmd_prechk(4) == 0)
        return 0;

    *(int *)(req + 0x0) = lba;
    *(int *)(req + 0x4) = sectors;
    *(void **)(req + 0x8) = buf;
    req[0xC] = mode[0];
    req[0xD] = mode[1];
    req[0xE] = mode[2];
    *(void **)(req + 0x10) = _sceCd_rd_intr_data;
    *(void **)(req + 0x14) = &_sceCd_Read_cur_pos;

    switch (mode[2]) {
    case 1:
        byte_count = sectors * 0x918;
        break;
    case 2:
        byte_count = sectors * 0x924;
        break;
    case 0:
    default:
        byte_count = sectors * 0x800;
        break;
    }

    _sceCd_Read_cur_pos = 0;
    if ((_sceCd_ee_read_mode & 2) == 0)
        sceSifWriteBackDCache(buf, byte_count);
    sceSifWriteBackDCache(_sceCd_rd_intr_data, 0x90);
    sceSifWriteBackDCache(req, 0x18);
    sceSifWriteBackDCache(&_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0)
        scePrintf(STR_cdread_cmd_01F26550);

    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(_sceCd_cd_ncmd, 1, 1, req, 0x18, 0, 0,
                      _sceCd_cd_read_intr, _sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0)
        scePrintf(STR_cdread_end_01F26568);
    return 1;
}
