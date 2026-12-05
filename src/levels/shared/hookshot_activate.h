    Rec *rec = o->rec;
    Sub *sub = o->sub;

    if (HOOKSHOT_SOUND == 0) {
        HOOKSHOT_SOUND = GET_HOOKSHOT_SOUND(0x8de63d54u);
    }
    rec->timer = rec->timer * 0.033333335f;
    sub->f18 = rec->radius * rec->radius;
    if (Rebase(&rec->ref) && rec->ref.link->count <= rec->age) {
        rec->age = 0;
    }
    if (HOOKSHOT_SLOT_DISABLED(rec->restrict_slot[0], rec->restrict_slot[1], rec->restrict_slot[2]))
        return -1;
    sub->w10 = (int)o;
    sub->w14 = 0;
    sub->w00 = 0;
    sub->b0F = 0;
    sub->b0E = 5;
    REGISTER_HOOKSHOT(&HOOKSHOT_OBJECT_POOL, sub, o->pos, o->pos, 0x1410);
    o->b76 = 0x40;
    o->b77 = 0x80;
    o->b46 = 0;
    if (rec->hot != 0) {
        o->color = 0xFF00FFFF;
    } else {
        o->color = 0xFF00FF00;
    }
    return 1;
