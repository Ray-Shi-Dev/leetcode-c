struct ListNode *addTwoNumbers(struct ListNode *l1, struct ListNode *l2) {

    /* ==========================================================
     * STEP 1: list -> array
     * Copy every digit of l1 into A and l2 into B; count n, m.
     * ========================================================== */

    /* ---- 1-1 declare arrays and counters ---- */
    int A[100];                  // digits of l1
    int B[100];                  // digits of l2
    int n = 0;                   // digits copied from l1
    int m = 0;                   // digits copied from l2

    /* ---- 1-2 copy l1 ---- */
    struct ListNode *p = l1;     // walker, starts at head of l1
    while (p != NULL) {
        A[n] = p->val;           // copy this digit
        n = n + 1;               // next slot
        p = p->next;             // move to next node
    }

    /* ---- 1-3 copy l2 ---- */
    p = l2;                      // walker restarts at head of l2
    while (p != NULL) {
        B[m] = p->val;
        m = m + 1;
        p = p->next;
    }


    /* ==========================================================
     * STEP 2: column addition, right to left
     * Each column: s = a + b + carry; write s % 10 into R.
     * Answer ends up in R[k+1] .. R[100].
     * ========================================================== */

    /* ---- 2-1 declare result array and three fingers ---- */
    int R[101];                  // result digits (at most 101)
    int k = 100;                 // finger k: where to write in R
    int i = n - 1;               // finger i: ones digit of A
    int j = m - 1;               // finger j: ones digit of B
    int carry = 0;               // carry from previous column

    /* ---- 2-2 add column by column ---- */
    while (i >= 0 || j >= 0) {   // A or B still has digits
        int a = 0;               // A's digit, 0 if none
        int b = 0;               // B's digit, 0 if none
        if (i >= 0) {
            a = A[i];
        }
        if (j >= 0) {
            b = B[j];
        }
        int s = a + b + carry;   // column sum
        R[k] = s % 10;           // write ones digit of sum
        carry = s / 10;          // 1 if sum >= 10
        k = k - 1;               // all fingers move left
        i = i - 1;
        j = j - 1;
    }

    /* ---- 2-3 leftover carry ---- */
    if (carry == 1) {            // e.g. 999 + 1
        R[k] = 1;
        k = k - 1;
    }


    /* ==========================================================
     * STEP 3: array -> new list (dummy + tail, as in Q1)
     * ========================================================== */

    /* ---- 3-1 dummy node and tail pointer ---- */
    struct ListNode dummy;                // a node itself, not a pointer
    dummy.next = NULL;
    struct ListNode *tail = &dummy;       // tail points to the last node

    /* ---- 3-2 one new node per digit ---- */
    int t;
    for (t = k + 1; t <= 100; t = t + 1) {
        struct ListNode *newNode = (struct ListNode *)malloc(sizeof(struct ListNode));
        newNode->val = R[t];              // fill digit
        newNode->next = NULL;             // it is the last node for now
        tail->next = newNode;             // link after tail
        tail = newNode;                   // tail moves to new node
    }

    /* ---- 3-3 return ---- */
    return dummy.next;                    // first real digit
}
