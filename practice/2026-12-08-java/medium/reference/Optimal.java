import java.util.*;
public class Solution {
    public static long countSpans(int[] ids, int k, int minLength) {
        return atMost(ids,k,minLength)-atMost(ids,k-1,minLength);
    }
    private static long atMost(int[] ids,int k,int minLength){
        if(k<=0) return 0;
        Map<Integer,Integer> counts=new HashMap<>();
        int left=0; long total=0;
        for(int right=0;right<ids.length;right++){
            counts.merge(ids[right],1,Integer::sum);
            while(counts.size()>k){
                int x=ids[left++], f=counts.get(x);
                if(f==1) counts.remove(x); else counts.put(x,f-1);
            }
            total+=Math.max(0,right-left-minLength+2);
        }
        return total;
    }
}
