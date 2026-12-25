class Solution {
public:
    int flipLights(int n, int presses) {

        set<string> st;

        n = min(n, 6);

        for (int mask = 0; mask < 16; mask++) {

            int cnt = __builtin_popcount(mask);

            // Check if exactly presses operations are possible
            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            string s = "";

            for (int i = 1; i <= n; i++) {

                bool on = true;

                // Button 1: Flip all bulbs
                if (mask & 1)
                    on = !on;

                // Button 2: Flip even bulbs
                if ((mask & 2) && i % 2 == 0)
                    on = !on;

                // Button 3: Flip odd bulbs
                if ((mask & 4) && i % 2 == 1)
                    on = !on;

                // Button 4: Flip bulbs at 3k + 1
                if ((mask & 8) && i % 3 == 1)
                    on = !on;

                s += (on ? '1' : '0');
            }

            st.insert(s);
        }

        return st.size();
    }
};
