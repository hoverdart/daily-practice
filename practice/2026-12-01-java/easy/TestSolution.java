import java.util.Random;

public class TestSolution {
    static int checks;
    static void check(int[] values) {
        Solution.Node[] original = new Solution.Node[values.length];
        for (int i = 0; i < values.length; i++) {
            original[i] = new Solution.Node(values[i]);
            if (i > 0) original[i-1].next = original[i];
        }
        Solution.Node[] out = Solution.split(values.length == 0 ? null : original[0]);
        if (out == null || out.length != 2) throw new AssertionError("expected two heads");
        for (int parity = 0; parity < 2; parity++) {
            Solution.Node p = out[parity];
            for (int i = parity; i < original.length; i += 2) {
                if (p != original[i] || p.value != values[i])
                    throw new AssertionError("identity/order/value at " + i);
                p = p.next;
            }
            if (p != null) throw new AssertionError("chain did not terminate");
        }
        checks++;
    }
    public static void main(String[] args) {
        check(new int[]{}); check(new int[]{5}); check(new int[]{7,9});
        check(new int[]{8,8,-1,4,2}); check(new int[]{1,1,1,1});
        check(new int[]{Integer.MIN_VALUE, Integer.MAX_VALUE, 0});
        Random r = new Random(20261201L);
        for (int t = 0; t < 1000; t++) {
            int[] a = new int[r.nextInt(80)];
            for (int i = 0; i < a.length; i++) a[i] = r.nextInt(11)-5;
            check(a);
        }
        check(new int[200000]);
        System.out.println("PASS easy: " + checks + " checks");
    }
}
