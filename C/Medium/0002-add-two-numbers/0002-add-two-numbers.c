#include <stdlib.h>

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode head = {0, NULL};
    struct ListNode* cur = &head;
    register int carry = 0;

    while (l1 && l2) {
        register int v = l1->val + l2->val + carry;
        carry = v >= 10;
        cur = cur->next = (struct ListNode*)malloc(sizeof(struct ListNode));
        cur->val = carry ? v - 10 : v;
        l1 = l1->next;
        l2 = l2->next;
    }

    struct ListNode* rem = l1 ? l1 : l2;
    while (rem) {
        register int v = rem->val + carry;
        carry = v >= 10;
        cur = cur->next = (struct ListNode*)malloc(sizeof(struct ListNode));
        cur->val = carry ? v - 10 : v;
        rem = rem->next;
    }

    if (carry) {
        cur = cur->next = (struct ListNode*)malloc(sizeof(struct ListNode));
        cur->val = 1;
    }

    cur->next = NULL;
    return head.next;
}