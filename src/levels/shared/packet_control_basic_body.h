    int level;
    int capped;
    unsigned int word;
    unsigned int high;
    unsigned int mode;

    if (kind == 4) {
        level = 9;
    } else {
        capped = 3;
        if (kind < 3)
            capped = kind;
        kind = packet_value_or_zero(capped, -1);
        level = 19 - kind;
    }
    high = (unsigned int)level << 27;
    mode = PACKET_MODE_TABLE[index];
    word = high | (mode << 16) | 0x70C4u;
    PACKET_INITIALIZE(record, word, (unsigned int)PACKET_FIRST_ADDRESS, 0x6C, 0, -1, (unsigned int)PACKET_LAST_ADDRESS);
