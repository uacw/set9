#pragma once

#include <bits/stdc++.h>
using namespace std;

struct SortMetrics {
    long long symbolOps = 0;
};

namespace StringSorts {
    int lexCompare(const string& a, const string& b, SortMetrics& metrics, int start = 0) {
        int i = start;
        int n = (int)a.size();
        int m = (int)b.size();

        while (i < n && i < m) {
            metrics.symbolOps++;
            if ((unsigned char)a[i] < (unsigned char)b[i]) return -1;
            if ((unsigned char)a[i] > (unsigned char)b[i]) return 1;
            i++;
        }

        if (n == m) return 0;
        return n < m ? -1 : 1;
    }

    int charAt(const string& s, int d) {
        if (d >= (int)s.size()) return -1;
        return (unsigned char)s[d];
    }

    int codeAt(const string& s, int d, SortMetrics& metrics) {
        metrics.symbolOps++;
        if (d >= (int)s.size()) return 0;
        return (unsigned char)s[d] + 1;
    }

    void standardQuickSort(vector<string>& a, int l, int r, SortMetrics& metrics) {
        if (l >= r) return;

        int i = l;
        int j = r;
        string pivot = a[l + (r - l) / 2];

        while (i <= j) {
            while (lexCompare(a[i], pivot, metrics) < 0) i++;
            while (lexCompare(a[j], pivot, metrics) > 0) j--;

            if (i <= j) {
                swap(a[i], a[j]);
                i++;
                j--;
            }
        }

        if (l < j) standardQuickSort(a, l, j, metrics);
        if (i < r) standardQuickSort(a, i, r, metrics);
    }

    void standardQuickSort(vector<string>& a, SortMetrics& metrics) {
        if (!a.empty()) {
            standardQuickSort(a, 0, (int)a.size() - 1, metrics);
        }
    }

    void standardMergeSort(vector<string>& a, vector<string>& tmp, int l, int r, SortMetrics& metrics) {
        if (r - l <= 1) return;

        int mid = (l + r) / 2;
        standardMergeSort(a, tmp, l, mid, metrics);
        standardMergeSort(a, tmp, mid, r, metrics);

        int i = l;
        int j = mid;
        int k = l;

        while (i < mid && j < r) {
            if (lexCompare(a[i], a[j], metrics) <= 0) tmp[k++] = a[i++];
            else tmp[k++] = a[j++];
        }

        while (i < mid) tmp[k++] = a[i++];
        while (j < r) tmp[k++] = a[j++];

        for (int p = l; p < r; p++) {
            a[p] = tmp[p];
        }
    }

    void standardMergeSort(vector<string>& a, SortMetrics& metrics) {
        vector<string> tmp(a.size());
        standardMergeSort(a, tmp, 0, (int)a.size(), metrics);
    }

    void stringQuickSort(vector<string>& a, int l, int r, int d, SortMetrics& metrics) {
        if (l >= r) return;

        int lt = l;
        int gt = r;
        int i = l;
        int pivot = charAt(a[l + (r - l) / 2], d);

        while (i <= gt) {
            int cur = charAt(a[i], d);
            metrics.symbolOps++;

            if (cur < pivot) {
                swap(a[lt], a[i]);
                lt++;
                i++;
            } else if (cur > pivot) {
                swap(a[i], a[gt]);
                gt--;
            } else {
                i++;
            }
        }

        stringQuickSort(a, l, lt - 1, d, metrics);
        if (pivot != -1) stringQuickSort(a, lt, gt, d + 1, metrics);
        stringQuickSort(a, gt + 1, r, d, metrics);
    }

    void stringQuickSort(vector<string>& a, SortMetrics& metrics) {
        if (!a.empty()) {
            stringQuickSort(a, 0, (int)a.size() - 1, 0, metrics);
        }
    }

    struct Node {
        string value;
        int lcp;
    };

    pair<int, int> lcpCompare(const string& a, const string& b, int start, SortMetrics& metrics) {
        int i = start;
        int n = (int)a.size();
        int m = (int)b.size();

        while (i < n && i < m) {
            metrics.symbolOps++;
            if ((unsigned char)a[i] < (unsigned char)b[i]) return {-1, i};
            if ((unsigned char)a[i] > (unsigned char)b[i]) return {1, i};
            i++;
        }

        if (n == m) return {0, i};
        return {n < m ? -1 : 1, i};
    }

    vector<Node> stringMerge(const vector<Node>& left, const vector<Node>& right, SortMetrics& metrics) {
        vector<Node> result;
        result.reserve(left.size() + right.size());

        int i = 0;
        int j = 0;
        int ki = left.empty() ? 0 : left[0].lcp;
        int pj = right.empty() ? 0 : right[0].lcp;

        while (i < (int)left.size() && j < (int)right.size()) {
            if (ki > pj) {
                result.push_back({left[i].value, ki});
                i++;
                if (i < (int)left.size()) ki = left[i].lcp;
            } else if (ki < pj) {
                result.push_back({right[j].value, pj});
                j++;
                if (j < (int)right.size()) pj = right[j].lcp;
            } else {
                auto res = lcpCompare(left[i].value, right[j].value, ki, metrics);
                if (res.first <= 0) {
                    result.push_back({left[i].value, ki});
                    i++;
                    pj = res.second;
                    if (i < (int)left.size()) ki = left[i].lcp;
                } else {
                    result.push_back({right[j].value, pj});
                    j++;
                    ki = res.second;
                    if (j < (int)right.size()) pj = right[j].lcp;
                }
            }
        }

        while (i < (int)left.size()) {
            result.push_back({left[i].value, ki});
            i++;
            if (i < (int)left.size()) ki = left[i].lcp;
        }

        while (j < (int)right.size()) {
            result.push_back({right[j].value, pj});
            j++;
            if (j < (int)right.size()) pj = right[j].lcp;
        }

        if (!result.empty()) result[0].lcp = 0;
        return result;
    }

    vector<Node> stringMergeSortNodes(const vector<string>& a, int l, int r, SortMetrics& metrics) {
        if (r - l == 1) {
            return {{a[l], 0}};
        }

        int mid = (l + r) / 2;
        vector<Node> left = stringMergeSortNodes(a, l, mid, metrics);
        vector<Node> right = stringMergeSortNodes(a, mid, r, metrics);
        return stringMerge(left, right, metrics);
    }

    void stringMergeSort(vector<string>& a, SortMetrics& metrics) {
        if (a.empty()) return;

        vector<Node> nodes = stringMergeSortNodes(a, 0, (int)a.size(), metrics);
        for (int i = 0; i < (int)a.size(); i++) {
            a[i] = nodes[i].value;
        }
    }

    void msdRadixSort(vector<string>& a, vector<string>& tmp, int l, int r, int d, SortMetrics& metrics, bool useQuick) {
        if (r - l <= 1) return;
        if (useQuick && r - l < 74) {
            stringQuickSort(a, l, r - 1, d, metrics);
            return;
        }

        const int R = 256;
        vector<int> cnt(R + 1, 0);

        for (int i = l; i < r; i++) {
            cnt[codeAt(a[i], d, metrics)]++;
        }

        vector<int> pos(R + 1);
        int cur = l;
        for (int c = 0; c <= R; c++) {
            pos[c] = cur;
            cur += cnt[c];
        }

        vector<int> next = pos;
        for (int i = l; i < r; i++) {
            int c = codeAt(a[i], d, metrics);
            tmp[next[c]++] = a[i];
        }

        for (int i = l; i < r; i++) {
            a[i] = tmp[i];
        }

        int start = l;
        for (int c = 0; c <= R; c++) {
            int finish = start + cnt[c];
            if (c > 0 && finish - start > 1) {
                msdRadixSort(a, tmp, start, finish, d + 1, metrics, useQuick);
            }
            start = finish;
        }
    }

    void msdRadixSort(vector<string>& a, SortMetrics& metrics, bool useQuick) {
        vector<string> tmp(a.size());
        msdRadixSort(a, tmp, 0, (int)a.size(), 0, metrics, useQuick);
    }
}
