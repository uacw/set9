#pragma once

#include <bits/stdc++.h>
using namespace std;

class StringGenerator {
public:
    explicit StringGenerator(unsigned int seed = mt19937::default_seed) : rng(seed) {
        alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-";
    }

    vector<pair<string, vector<string>>> generateAll(int n) {
        vector<pair<string, vector<string>>> result;

        vector<string> randomData = randomArray(n);
        result.push_back({"random", randomData});

        vector<string> reversed = randomData;
        sort(reversed.begin(), reversed.end());
        reverse(reversed.begin(), reversed.end());
        result.push_back({"reversed", reversed});

        vector<string> almost = randomData;
        sort(almost.begin(), almost.end());
        makeSwaps(almost);
        result.push_back({"almost_sorted", almost});

        vector<string> prefix = commonPrefixArray(n);
        result.push_back({"common_prefix", prefix});

        return result;
    }

private:
    string alphabet;
    mt19937 rng;

    string randomString(int minLen = 10, int maxLen = 200) {
        uniform_int_distribution<int> lenDist(minLen, maxLen);
        uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        int len = lenDist(rng);
        string s;
        s.reserve(len);

        for (int i = 0; i < len; i++) {
            s.push_back(alphabet[charDist(rng)]);
        }

        return s;
    }

    vector<string> randomArray(int n) {
        vector<string> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = randomString();
        }
        return a;
    }

    vector<string> commonPrefixArray(int n) {
        string prefix = randomString(60, 60);
        vector<string> a(n);

        for (int i = 0; i < n; i++) {
            string tail = randomString(10, 140);
            a[i] = prefix + tail;
        }

        shuffle(a.begin(), a.end(), rng);
        return a;
    }

    void makeSwaps(vector<string>& a) {
        for (int l = 0; l < (int)a.size(); l += 100) {
            int r = min(l + 99, (int)a.size() - 1);
            if (l >= r) continue;

            uniform_int_distribution<int> pos(l, r);
            int x = pos(rng);
            int y = pos(rng);
            while (x == y) {
                y = pos(rng);
            }

            swap(a[x], a[y]);
        }
    }
};
