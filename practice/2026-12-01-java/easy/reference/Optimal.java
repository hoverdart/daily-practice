public class Solution {
    public static class Node {
        public int value;
        public Node next;
        public Node(int value) { this.value = value; }
    }
    public static Node[] split(Node head) {
        Node even = new Node(0), odd = new Node(0);
        Node e = even, o = odd;
        boolean isEven = true;
        while (head != null) {
            Node next = head.next;
            head.next = null;
            if (isEven) { e.next = head; e = head; }
            else { o.next = head; o = head; }
            isEven = !isEven;
            head = next;
        }
        return new Node[]{even.next, odd.next};
    }
}
