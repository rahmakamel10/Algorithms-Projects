// Max Profit Finder: divide-and-conquer maximum subarray vs linear scan
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// gain of the subarray changes[from..to]
struct Result { long long sum; int from, to; };

Result crossing(const vector<long long>& d, int lo, int mid, int hi) {
    long long sum = 0, left = 0, right = 0;
    int from = mid, to = mid + 1;
    for (int i = mid; i >= lo; i--) {
        sum += d[i];
        if (i == mid || sum > left) { left = sum; from = i; }
    }
    sum = 0;
    for (int i = mid + 1; i <= hi; i++) {
        sum += d[i];
        if (i == mid + 1 || sum > right) { right = sum; to = i; }
    }
    return {left + right, from, to};
}

Result divideAndConquer(const vector<long long>& d, int lo, int hi) {  // O(n log n)
    if (lo == hi) return {d[lo], lo, lo};
    int mid = (lo + hi) / 2;
    Result a = divideAndConquer(d, lo, mid);
    Result b = divideAndConquer(d, mid + 1, hi);
    Result c = crossing(d, lo, mid, hi);
    if (a.sum >= b.sum && a.sum >= c.sum) return a;
    return b.sum >= c.sum ? b : c;
}

Result linearScan(const vector<long long>& d) {  // Kadane, O(n)
    Result best = {d[0], 0, 0};
    long long cur = 0;
    int start = 0;
    for (int i = 0; i < (int)d.size(); i++) {
        if (cur <= 0) { cur = d[i]; start = i; }
        else cur += d[i];
        if (cur > best.sum) best = {cur, start, i};
    }
    return best;
}

void report(const string& name, const Result& r, const vector<string>& day, const vector<long long>& price) {
    cout << name << ":\n";
    if (r.sum <= 0) { cout << "  No profitable trade.\n"; return; }
    // change i is price[i+1] - price[i], so buy on day 'from' and sell on day 'to + 1'
    cout << "  Buy  on " << day[r.from] << " at " << price[r.from] / 100.0 << "\n"
         << "  Sell on " << day[r.to + 1] << " at " << price[r.to + 1] / 100.0 << "\n"
         << "  Profit = " << r.sum / 100.0 << "\n";
}

int main(int argc, char* argv[]) {
    string file = argc > 1 ? argv[1] : "prices.csv";
    ifstream in(file);
    if (!in) { cerr << "Cannot open " << file << "\n"; return 1; }

    vector<string> day;
    vector<long long> price;  // stored in cents to avoid rounding errors
    string line;
    getline(in, line);  // header
    while (getline(in, line)) {
        stringstream ss(line);
        string d, p;
        if (getline(ss, d, ',') && getline(ss, p)) {
            day.push_back(d);
            price.push_back((long long)(stod(p) * 100 + 0.5));
        }
    }
    if (price.size() < 2) { cerr << "Need at least 2 prices.\n"; return 1; }

    vector<long long> change;
    for (size_t i = 1; i < price.size(); i++) change.push_back(price[i] - price[i - 1]);

    report("Divide and conquer  O(n log n)", divideAndConquer(change, 0, change.size() - 1), day, price);
    report("Linear scan         O(n)", linearScan(change), day, price);
}
