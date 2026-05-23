#include <bits/stdc++.h>
#include "StringGenerator.h"
#include "StringSortTester.h"
using namespace std;

int main(int argc, char** argv) {
    int repetitions = 7;
    if (argc > 1) {
        repetitions = max(1, atoi(argv[1]));
    }

    StringGenerator generator(3052701374u);
    vector<pair<string, vector<string>>> data = generator.generateAll(3000);

    StringSortTester tester(repetitions);
    tester.run(data, "results/results.csv");

    return 0;
}
