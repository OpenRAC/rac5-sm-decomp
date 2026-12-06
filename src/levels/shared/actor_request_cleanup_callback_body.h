    Handler *handler = object->handler;
    if (active == 0) {
        Requests *requests = &handler->requests;
        Obj *tracked;
        if (requests->first != 0) {
            func_07FAE8((struct O07C670 *)requests->first, 1);
            requests->first = 0;
        }
        if (requests->second != 0) {
            func_083F98(requests->second);
            requests->second = 0;
        }
        func_1E7138((struct S1E7138 *)handler->sequence);
        tracked = handler->tracked;
        if (tracked != 0) {
            func_07FAE8((struct O07C670 *)tracked, 1);
            if (tracked->flags & 6)
                func_07FC48((char *)tracked);
            handler->tracked = 0;
        }
    } else {
        handler->tracked = func_17B010(object, -1);
        if (handler->tracked == 0)
            func_07FAE8((struct O07C670 *)object, 1);
    }
