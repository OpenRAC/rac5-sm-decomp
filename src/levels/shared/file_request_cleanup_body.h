    CLEANUP_FLAG = 0;
    if (REQUEST_ACTIVE) {
        CANCEL_REQUEST();
        REQUEST_ACTIVE = 0;
        if (CLOSE_PENDING)
            CLOSE_REQUEST(*(int *)(REQUEST_DESCRIPTOR + 16));
    }
