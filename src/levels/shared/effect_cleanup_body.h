    struct Rec *rec;

    rec = o->rec;
    if (rec->w38 != 0) {
        RELEASE_HANDLE(rec->w38);
        rec->w38 = 0;
    }
    if (rec->w3C != 0) {
        RELEASE_HANDLE(rec->w3C);
        rec->w3C = 0;
    }
    if (rec->w0C != 0) {
        ((struct DispatchPrefix *)LOOKUP_DISPATCH(rec->w0C))->callback(rec->w0C, o, 2);
    }
    RESET_RECORD((char *)rec + 0xD4);
    RESET_RECORD((char *)rec + 0x110);
    RESET_RECORD((char *)rec + 0x5C);
    RESET_RECORD((char *)rec + 0x98);
    rec->b185 = 0;
