import java.util.HashMap;
import java.util.Map;

public class Solution {
    public static int shortestBlock(int[] ids, int D, int R) {
        Map<Integer,Integer> counts = new HashMap<>();
        int left = 0, repeated = 0, best = ids.length + 1;
        for (int right = 0; right < ids.length; right++) {
            int id = ids[right], old = counts.getOrDefault(id, 0);
            counts.put(id, old + 1);
            if (old == 1) repeated++;
            while (counts.size() >= D && repeated >= R) {
                best = Math.min(best, right - left + 1);
                int removed = ids[left++], count = counts.get(removed);
                if (count == 2) repeated--;
                if (count == 1) counts.remove(removed);
                else counts.put(removed, count - 1);
            }
        }
        return best > ids.length ? -1 : best;
    }
}
