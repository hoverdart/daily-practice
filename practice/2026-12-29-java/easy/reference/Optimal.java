public class Solution {
    public static int retainLatest(int[] ids, int[] values, int k) {
        int write = 0;
        for (int start = 0; start < ids.length;) {
            int end = start + 1;
            while (end < ids.length && ids[end] == ids[start]) end++;
            for (int read = Math.max(start, end - k); read < end; read++) {
                ids[write] = ids[read];
                values[write++] = values[read];
            }
            start = end;
        }
        return write;
    }
}
