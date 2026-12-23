/* RAC5 role
 * Symbol: sceSifInitRpc
 * Name: sceSifInitRpc
 * Kind: recovered
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Prepares the remote call library once: starts the command layer,
 *   sets up the packet tables, installs the four command handlers and
 *   announces the main processor to the I/O processor. Waits until the other
 *   side has answered.
 * Evidence: The boot symbol table names this address. func_01ED4300 handles
 *   bind requests, func_01ED4520 calls and func_01ED4198 data requests; each
 *   receives the shared state D_01FE58C0. func_01ED4088 handles the replies.
 *   The software register 0 shows the answer.
 * Scope: SCUS_976.15, BOOT 0x01ED3D88, one placement
 */

/* USA boot 0x01ED3D88, 412 bytes. Adapted from OpenRAC/rac2-decomp
 * src/core/0011CF78.c, itself from OpenRAC/rac1-decomp src/core/00119D88.c
 * (Lombyte, MIT).
 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef void VOID;
#define NULL ((void *)0)

#include "sif_rpc_layout.h" /* sha256: 73c843a17cd4c6211ffa4ae5ace359a25368db2fffc309c6f61839ad8057422e */

extern s32 D_01EFEF54;
extern u8 D_01FE40C0[];
extern u8 D_01FE48C0[];
extern u8 D_01FE50C0[];
extern SifRpcData D_01FE58C0;

extern s32 DIntr(void);
extern s32 EIntr(void);
extern void sceSifInitCmd(void);
extern u32 sceSifGetReg(u32 reg);
extern u32 sceSifSetReg(u32 reg, u32 val);
extern void sceSifAddCmdHandler(u32 cid, void *handler, void *data);
extern u32 sceSifSendCmd(u32 cid, void *packet, s32 size, void *src, void *dst, s32 dsize);
extern u32 sceSifGetSreg(u32 reg);

extern void func_01ED4088(void *request);
extern void func_01ED4300(void *request, SifRpcData *rpc);
extern void func_01ED4198(void *request, SifRpcData *rpc);
extern void func_01ED4520(void *packet, SifRpcData *rpc);

void sceSifInitRpc(u32 mode) {
    s32 *packet;

    DIntr();
    if (D_01EFEF54) {
        EIntr();
        return;
    }
    D_01EFEF54 = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    D_01FE58C0.pkt_table = (void *)((u32)D_01FE40C0 | 0x20000000);
    D_01FE58C0.pkt_table_len = 32;
    D_01FE58C0.unk0C = 0;
    D_01FE58C0.unk10 = 0;
    D_01FE58C0.rdata_table = (void *)((u32)D_01FE48C0 | 0x20000000);
    D_01FE58C0.rdata_table_len = 32;
    D_01FE58C0.client_table = (void *)((u32)D_01FE50C0 | 0x20000000);
    D_01FE58C0.client_table_len = 32;
    D_01FE58C0.rdata_table_idx = 0;
    D_01FE58C0.pid = 1;
    sceSifAddCmdHandler(0x80000008, (void *)func_01ED4088, &D_01FE58C0);
    sceSifAddCmdHandler(0x80000009, (void *)func_01ED4300, &D_01FE58C0);
    sceSifAddCmdHandler(0x8000000A, (void *)func_01ED4520, &D_01FE58C0);
    sceSifAddCmdHandler(0x8000000C, (void *)func_01ED4198, &D_01FE58C0);
    EIntr();
    if (sceSifGetReg(0x80000002)) {
        return;
    }
    packet = (s32 *)(D_01FE40C0 + 64);
    packet[3] = 1;
    sceSifSendCmd(0x80000002, packet, 16, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {
    }
    sceSifSetReg(0x80000002, 1);
}
