#pragma once

#include <bits/stdc++.h>
#include <filesystem>
#include "StringSorts.h"
using namespace std;

class StringSortTester {
public:
    explicit StringSortTester(int repetitions = 7) : repetitions(repetitions) {
        for (int n = 100; n <= 3000; n += 100) {
            sizes.push_back(n);
        }

        algorithms = {
            "standard_quicksort",
            "standard_mergesort",
            "string_quicksort",
            "string_mergesort",
            "msd_radix",
            "msd_radix_quick"
        };
    }

    void run(const vector<pair<string, vector<string>>>& data, const string& outputPath) {
        filesystem::create_directories(filesystem::path(outputPath).parent_path());
        ofstream out(outputPath);
        out << "dataset,size,algorithm,run,time_us,symbol_ops\n";

        for (const auto& block : data) {
            const string& dataset = block.first;
            const vector<string>& source = block.second;

            for (int size : sizes) {
                vector<string> sample(source.begin(), source.begin() + size);

                for (const string& algorithm : algorithms) {
                    for (int runId = 1; runId <= repetitions; runId++) {
                        int batch = max(10, 30000 / size);
                        long long totalOps = 0;

                        auto start = chrono::steady_clock::now();
                        for (int batchId = 0; batchId < batch; batchId++) {
                            vector<string> a = sample;
                            SortMetrics metrics;
                            applySort(algorithm, a, metrics);

                            if (!is_sorted(a.begin(), a.end())) {
                                throw runtime_error("sort failed: " + algorithm);
                            }

                            totalOps += metrics.symbolOps;
                        }
                        auto finish = chrono::steady_clock::now();

                        long long totalUs = chrono::duration_cast<chrono::microseconds>(finish - start).count();
                        double timeUs = (double)totalUs / batch;
                        double symbolOps = (double)totalOps / batch;
                        out << dataset << ','
                            << size << ','
                            << algorithm << ','
                            << runId << ','
                            << timeUs << ','
                            << symbolOps << '\n';
                    }
                }
            }
        }
    }

private:
    int repetitions;
    vector<int> sizes;
    vector<string> algorithms;

    void applySort(const string& algorithm, vector<string>& a, SortMetrics& metrics) {
        if (algorithm == "standard_quicksort") {
            StringSorts::standardQuickSort(a, metrics);
        } else if (algorithm == "standard_mergesort") {
            StringSorts::standardMergeSort(a, metrics);
        } else if (algorithm == "string_quicksort") {
            StringSorts::stringQuickSort(a, metrics);
        } else if (algorithm == "string_mergesort") {
            StringSorts::stringMergeSort(a, metrics);
        } else if (algorithm == "msd_radix") {
            StringSorts::msdRadixSort(a, metrics, false);
        } else if (algorithm == "msd_radix_quick") {
            StringSorts::msdRadixSort(a, metrics, true);
        }
    }
};
