import java.util.*;
public class Solution {
    public static int[] thresholds(int[] scores, int k) {
        PriorityQueue<Integer> heap = new PriorityQueue<>(Comparator.reverseOrder());
        Set<Integer> retained = new HashSet<>();
        int[] out = new int[scores.length];
        for (int i = 0; i < scores.length; i++) {
            int x = scores[i];
            if (!retained.contains(x)) {
                if (heap.size() < k) {
                    heap.add(x); retained.add(x);
                } else if (x < heap.peek()) {
                    retained.remove(heap.remove());
                    heap.add(x); retained.add(x);
                }
            }
            out[i] = heap.size() == k ? heap.peek() : -1;
        }
        return out;
    }
}
