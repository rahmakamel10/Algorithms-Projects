// Benchmark: Heap sort vs Quick sort vs Merge sort
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include "svg.h"
using namespace std;

void heapify(vector<int>& a, int n, int i) {
    while (true) {
        int big = i, l = 2 * i + 1, r = l + 1;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) return;
        swap(a[i], a[big]);
        i = big;
    }
}
void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);
        heapify(a, end, 0);
    }
}

mt19937 rng(7);
void quickRec(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[uniform_int_distribution<int>(lo, hi)(rng)];
    int i = lo, j = hi;
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) swap(a[i++], a[j--]);
    }
    quickRec(a, lo, j);
    quickRec(a, i, hi);
}
void quickSort(vector<int>& a) { quickRec(a, 0, (int)a.size() - 1); }

void mergeRec(vector<int>& a, vector<int>& tmp, int l, int r) {
    if (r - l < 2) return;
    int m = (l + r) / 2;
    mergeRec(a, tmp, l, m);
    mergeRec(a, tmp, m, r);
    merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, tmp.begin() + l);
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
}
void mergeSortAll(vector<int>& a) {
    vector<int> tmp(a.size());
    mergeRec(a, tmp, 0, a.size());
}

double timeIt(void (*f)(vector<int>&), const vector<int>& data) {
    double total = 0;
    for (int run = 0; run < 3; run++) {
        vector<int> a = data;
        auto s = chrono::steady_clock::now();
        f(a);
        auto e = chrono::steady_clock::now();
        if (!is_sorted(a.begin(), a.end())) { cerr << "Sort failed!\n"; exit(1); }
        total += chrono::duration<double, milli>(e - s).count();
    }
    return total / 3;
}

int main() {
    vector<int> sizes = {10000, 100000, 500000, 1000000, 2000000, 4000000};
    vector<Series> s = {{"Heap sort", "red", {}}, {"Quick sort", "blue", {}}, {"Merge sort", "green", {}}};
    void (*sorts[3])(vector<int>&) = {heapSort, quickSort, mergeSortAll};
    ofstream csv("results.csv");
    csv << "n,heap_ms,quick_ms,merge_ms\n";
    cout << left << setw(10) << "n" << setw(12) << "heap(ms)" << setw(12) << "quick(ms)" << "merge(ms)\n";

    for (int n : sizes) {
        vector<int> data(n);
        for (int& v : data) v = rng() % 1000000000;
        cout << setw(10) << n;
        csv << n;
        for (int k = 0; k < 3; k++) {
            double t = timeIt(sorts[k], data);
            s[k].y.push_back(t);
            cout << setw(12) << t;
            csv << "," << t;
        }
        cout << endl;
        csv << "\n";
    }
    saveChart("comparison.svg", "Heap vs Quick vs Merge (random data)", sizes, s);
    cout << "\nSaved results.csv and comparison.svg\n";
}
