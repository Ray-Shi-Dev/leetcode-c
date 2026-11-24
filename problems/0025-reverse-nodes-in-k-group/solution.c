/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    typedef struct ListNode ListNode;
    if (head == NULL) return NULL;

    /* ==========================================================
     * STEP 1: list -> array of node addresses
     * Values may not change, so we reorder the nodes themselves.
     * ========================================================== */

    /* ---- 1-1 declare address array and counter ---- */
    static ListNode *P[100000];   // P[i]: address of the i-th node
    int n = 0;                    // addresses stored so far

    /* ---- 1-2 walk the list, store each address ---- */
    ListNode *p = head;           // walker
    while (p != NULL) {
        P[n] = p;                 // store the address p, not p->val
        n = n + 1;
        p = p->next;
    }


    /* ==========================================================
     * STEP 2: reverse every full group of k inside the array
     * A last group with fewer than k nodes stays as it is.
     * ========================================================== */

    /* ---- 2-1 one group at a time ---- */
    int start;                    // first slot of this group
    for (start = 0; start + k <= n; start = start + k) {

        /* ---- 2-2 swap ends, move toward the middle ---- */
        int L = start;            // left hand: first slot of group
        int Rt = start + k - 1;   // right hand: last slot of group
        while (L < Rt) {
            ListNode *tmp = P[L]; // save left address
            P[L] = P[Rt];         // right goes to left
            P[Rt] = tmp;          // saved goes to right
            L = L + 1;
            Rt = Rt - 1;
        }
    }


    /* ==========================================================
     * STEP 3: relink next pointers in array order
     * P[0] -> P[1] -> ... -> P[n-1] -> NULL
     * ========================================================== */

    /* ---- 3-1 each node points to the next one in the array ---- */
    int i;
    for (i = 0; i < n - 1; i = i + 1) {
        P[i]->next = P[i + 1];
    }

    /* ---- 3-2 last node ends the list; return new head ---- */
    P[n - 1]->next = NULL;
    return P[0];
}
