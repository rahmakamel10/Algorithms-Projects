// Empirical analysis of Insertion Sort
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <functional>
#include "svg.h"
using namespace std;

struct Counts { long long comparisons = 0, shifts = 0; };

Counts insertionSort(vector<int>& a) {
    Counts c;
    for (size_t i = 1; i < a.size(); i++) {
        int key = a[i];
        size_t j = i;
        while (j > 0) {
            c.comparisons++;
            if (a[j - 1] <= key) break;
            a[j] = a[j - 1];
            c.shifts++;
            j--;
        }
        a[j] = key;
    }
    return c;
}

void mergeSort(vector<int>& a, vector<int>& tmp, int l, int r) {  // [l, r)
    if (r - l < 2) return;
    int m = (l + r) / 2;
    mergeSort(a, tmp, l, m);
    mergeSort(a, tmp, m, r);
    merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, tmp.begin() + l);
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
}

// average time in ms (repeats until at least 50 ms have been measured)
double timeIt(const vector<int>& input, const function<void(vector<int>&)>& sortFn) {
    double total = 0;
    int runs = 0;
    while (total < 50) {
        vector<int> a = input;
        auto s = chrono::steady_clock::now();
        sortFn(a);
        auto e = chrono::steady_clock::now();
        if (!is_sorted(a.begin(), a.end())) { cerr << "Sort failed!\n"; exit(1); }
        total += chrono::duration<double, milli>(e - s).count();
        runs++;
    }
    return total / runs;
}

int main() {
    vector<int> sizes = {100, 500, 1000, 2000, 3000, 4000, 5000};
    vector<string> types = {"sorted", "reversed", "random"};
    vector<Series> ins = {{"sorted", "green", {}}, {"reversed", "red", {}}, {"random", "blue", {}}};
    vector<Series> mer = {{"merge sorted", "green", {}}, {"merge reversed", "red", {}}, {"merge random", "blue", {}}};
    mt19937 rng(42);

    ofstream csv("results.csv");
    csv << "n,input,comparisons,shifts,insertion_ms,merge_ms\n";
    cout << left << setw(7) << "n" << setw(10) << "input" << setw(13) << "comparisons"
         << setw(11) << "shifts" << setw(15) << "insertion(ms)" << "merge(ms)\n";

    for (int n : sizes) {
        for (int t = 0; t < 3; t++) {
            vector<int> data(n);
            for (int i = 0; i < n; i++) data[i] = i;
            if (t == 1) reverse(data.begin(), data.end());
            if (t == 2) shuffle(data.begin(), data.end(), rng);

            vector<int> copyData = data;
            Counts c = insertionSort(copyData);
            double ti = timeIt(data, [](vector<int>& a) { insertionSort(a); });
            double tm = timeIt(data, [](vector<int>& a) {
                vector<int> tmp(a.size());
                mergeSort(a, tmp, 0, a.size());
            });
            ins[t].y.push_back(ti);
            mer[t].y.push_back(tm);

            cout << setw(7) << n << setw(10) << types[t] << setw(13) << c.comparisons
                 << setw(11) << c.shifts << setw(15) << ti << tm << "\n";
            csv << n << "," << types[t] << "," << c.comparisons << "," << c.shifts << "," << ti << "," << tm << "\n";
        }
    }

    saveChart("insertion_sort.svg", "Insertion sort: time vs n", sizes, ins);
    saveChart("insertion_vs_merge.svg", "Insertion sort vs Merge sort (random input)", sizes,
              {{"insertion", "blue", ins[2].y}, {"merge", "orange", mer[2].y}});

    // Compare with theory: c*n and c*n^2 fitted at the largest n
    double N = sizes.back();
    vector<double> linear, quadratic;
    for (int n : sizes) {
        linear.push_back(ins[0].y.back() * n / N);
        quadratic.push_back(ins[1].y.back() * (n / N) * (n / N));
    }
    saveChart("best_vs_On.svg", "Sorted input vs O(n)", sizes,
              {{"measured (sorted)", "green", ins[0].y}, {"c*n", "gray", linear}});
    saveChart("worst_vs_On2.svg", "Reversed input vs O(n^2)", sizes,
              {{"measured (reversed)", "red", ins[1].y}, {"c*n^2", "gray", quadratic}});
    cout << "\nSaved results.csv and 4 SVG charts.\n";
}
