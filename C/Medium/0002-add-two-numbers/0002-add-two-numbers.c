#include <stdlib.h>

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode* pool = (struct ListNode*)malloc(101 * sizeof(struct ListNode));
    int idx = 0, carry = 0;

    while (l1 && l2) {
        int s = l1->val + l2->val + carry;
        carry = s >= 10;
        pool[idx].val = carry ? s - 10 : s;
        pool[idx].next = &pool[idx + 1];
        idx++;
        l1 = l1->next;
        l2 = l2->next;
    }

    struct ListNode* rem = l1 ? l1 : l2;
    while (rem) {
        int s = rem->val + carry;
        carry = s >= 10;
        pool[idx].val = carry ? s - 10 : s;
        pool[idx].next = &pool[idx + 1];
        idx++;
        rem = rem->next;
    }

    if (carry) {
        pool[idx].val = 1;
        pool[idx].next = &pool[idx + 1];
        idx++;
    }

    if (idx == 0) {
        pool[0].val = 0;
        pool[0].next = NULL;
        return pool;
    }

    pool[idx - 1].next = NULL;
    return pool;
}