/* MATCHING — SLL unlink/relink leaf @ 0x1E2C2EC size=18
 * if node==0 rts; walk cur=start; nxt=[cur]; if nxt!=node continue else [cur]=[node] rts
 * stock 072202080524004410f2fb1f004208442000 — pure C (-Oz -fno-builtin)
 */
void FUN_01e2c2ec(void **start, void **node)
{
    void **cur;
    void **nxt;

    if (node == (void **)0)
        return;

    for (cur = start; ; cur = nxt) {
        if (cur == (void **)0)
            return;
        nxt = (void **)*cur;
        if (nxt == node) {
            *cur = *node;
            return;
        }
    }
}
