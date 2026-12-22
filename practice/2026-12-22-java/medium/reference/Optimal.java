import java.util.*;
public class Solution {
    public static int countWindows(int[] ids, int width, int repeated) {
        if(width>ids.length) return 0;
        Map<Integer,Integer> counts=new HashMap<>();
        int duplicates=0, answer=0;
        for(int right=0;right<ids.length;right++){
            int x=ids[right], old=counts.getOrDefault(x,0);
            counts.put(x,old+1);
            if(old==1) duplicates++;
            if(right>=width){
                int y=ids[right-width], before=counts.get(y);
                if(before==2) duplicates--;
                if(before==1) counts.remove(y);
                else counts.put(y,before-1);
            }
            if(right>=width-1 && duplicates==repeated) answer++;
        }
        return answer;
    }
}
