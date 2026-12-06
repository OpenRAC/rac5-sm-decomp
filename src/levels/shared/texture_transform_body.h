    tDisplayList *d;

    if (TEXTURE_TRANSFORM_DIRTY != 0) {
        d = db_dlist.current;
        *(tTag *)d->tag = g_cntTag;
        *(u_long128 *)d->data = 0;
        *(unsigned int *)(d->data + 0xC) = 0x6C010014;
        *(u_long128 *)(d->data + 0x10) = TEXTURE_TRANSFORM_STATE;
        *(short *)d->tag = 2;
        d->tag = d->data + 0x20;
        d->data = d->data + 0x30;
        UPDATE_DISPLAY_MATRICES();
        TEXTURE_TRANSFORM_DIRTY = 1;
    }
