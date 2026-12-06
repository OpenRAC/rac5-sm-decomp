struct PadReply {
    int command;
    int reserved[2];
    int result;
};

extern int pad_act_req;
extern int pad_act_client[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int func_01EA43A0(void)
{
    struct PadReply *reply = (struct PadReply *)&pad_act_req;

    reply->command = 0x12;
    if (sceSifCallRpc(pad_act_client, 1, 0, reply, 0x80, reply, 0x80, 0, 0) < 0)
        return 0;
    return reply->result;
}
