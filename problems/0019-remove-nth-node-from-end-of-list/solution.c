/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* removeNthFromEnd(struct ListNode* head, int n) {
    /* 1. p from head to NULL */
    int sz = 0;
    struct ListNode *p = head;
    while (p != NULL) {
        sz = sz + 1;
        p = p->next;
    }

    /* 2. dummy before head */
    struct ListNode dummy;
    dummy.next = head;

    /* 3. prev from dummy sz - n */
    struct ListNode *prev = &dummy;
    int i;
    for (i = 0; i < sz - n; i = i + 1) {
        prev = prev->next;
    }

    /* 4. skip */
    struct ListNode *target = prev->next;
    prev->next = target->next;
    free(target);

    /* 5. head */
    return dummy.next;
}
