from cmath import inf
from typing import List, Optional
from collections import deque
from functools import cache
# Definition for singly-linked list.
class ListNode:
    def __init__(self, val=0, next=None):
        self.val = val
        self.next = next
class Solution:
    def deleteMiddle(self, head: Optional[ListNode]) -> Optional[ListNode]:
        virHead = ListNode(next=head)
        fast = head
        slow = head
        pre = virHead
        while fast != None and fast.next != None:
            pre = slow
            slow = slow.next
            fast = fast.next.next
        pre.next = slow.next
        return virHead.next

        





                
            

def main():
    triangle = [[1,2],[1,3],[3,4],[3,5]]
    print(Solution().assignEdgeWeights(triangle))


if __name__ == "__main__":
    main()