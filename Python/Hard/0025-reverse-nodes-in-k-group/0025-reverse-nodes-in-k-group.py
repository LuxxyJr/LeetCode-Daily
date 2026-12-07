class Solution:
    def reverseKGroup(self, head, k):
        if not head or k <= 1:
            return head

        dummy = ListNode(0)
        dummy.next = head
        group_prev = dummy

        while True:
            kth = group_prev
            for _ in range(k):
                kth = kth.next
                if not kth:
                    return dummy.next

            group_next = kth.next
            prev = group_next
            curr = group_prev.next

            while curr != group_next:
                nxt = curr.next
                curr.next = prev
                prev = curr
                curr = nxt

            new_group_head = kth
            new_group_tail = group_prev.next
            group_prev.next = new_group_head
            group_prev = new_group_tail