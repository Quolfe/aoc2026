import java.io.*;
import java.util.*;

import static java.lang.System.out;

public class Day01 {
    public static void main(String[] args) throws IOException {
        String fname = "input.txt";
        File f = new File(fname);

        Scanner in = new Scanner(f);
        part1(in);

        in = new Scanner(f);
        part2(in);
    }

    static void part1(Scanner in) {
        HashMap<Integer, Integer> nums = new HashMap<>();
        while (in.hasNext()) {
            int n = in.nextInt();
            nums.putIfAbsent(n, 0);
            nums.put(n, nums.get(n) + 1);
        }

        ArrayList<Integer> topNums = new ArrayList<>();
        ArrayList<Integer> topAmts = new ArrayList<>();
        int tempKey, tempVal;
        for (int key : nums.keySet()) {
            int val = nums.get(key);
            if (topNums.size() < 3) {
                topNums.add(key);
                topAmts.add(val);
                continue;
            }

            for (int i = 0; i < 3; i++) {
                if (val > topAmts.get(i)) {
                    tempKey = topNums.get(i);
                    tempVal = topAmts.get(i);
                    topNums.set(i, key);
                    topAmts.set(i, val);
                    key = tempKey;
                    val = tempVal;
                }
            }
        }

        int res = 1;
        for (int i = 0; i < 3; i++) {
            res *= topNums.get(i);
        }
        out.println(res);
    }

    static void part2(Scanner in) {
        HashMap<Integer, Integer> nums = new HashMap<>();
        while (in.hasNext()) {
            int n = in.nextInt();
            nums.putIfAbsent(n, 0);
            nums.put(n, nums.get(n) + 1);
        }

        ArrayList<Integer> topNums = new ArrayList<>();
        ArrayList<Integer> topAmts = new ArrayList<>();
        int tempKey, tempVal;
        for (int key : nums.keySet()) {
            int val = nums.get(key);
            if (topNums.size() < 3) {
                topNums.add(key);
                topAmts.add(val);
                continue;
            }

            for (int i = 0; i < 3; i++) {
                if (val < topAmts.get(i)) {
                    tempKey = topNums.get(i);
                    tempVal = topAmts.get(i);
                    topNums.set(i, key);
                    topAmts.set(i, val);
                    key = tempKey;
                    val = tempVal;
                }
            }
        }

        int res = 1;
        for (int i = 0; i < 3; i++) {
            res *= topNums.get(i);
        }
        out.println(res);
    }
}
