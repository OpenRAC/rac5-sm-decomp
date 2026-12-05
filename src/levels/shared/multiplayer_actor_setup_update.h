    ActorState *state = actor->privateState;

    if (actor->state == 1 && state->setupDone == 0) {
        func_170E08(actor, 4, D_001D79A8, D_001D79E8, 0, D_001D79D0,
                    D_001D79F8, &D_002E5A08, D_001D79B8);
        state->setupDone = 1;
        actor->flags |= 0x820U;
        func_06FBD0(actor, 0.0f, 0);
    }
