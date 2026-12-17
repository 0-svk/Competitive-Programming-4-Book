
#include <bits/stdc++.h>
using namespace std;

#define LSOne(S) ((S) & -(S))

typedef long long ll;
typedef vector<ll> vll;
typedef vector<int> vi;

// =====================================================
// Fenwick Tree (Binary Indexed Tree)
// =====================================================

class FenwickTree {
private:
    vll ft;

public:
    FenwickTree(int m) {
        ft.assign(m + 1, 0);
    }

    // Build Fenwick Tree in O(n)
    void build(const vll &f) {
        int m = (int)f.size() - 1;
        ft.assign(m + 1, 0);

        for (int i = 1; i <= m; ++i) {
            ft[i] += f[i];

            if (i + LSOne(i) <= m) {
                ft[i + LSOne(i)] += ft[i];
            }
        }
    }

    FenwickTree(const vll &f) {
        build(f);
    }

    // Build frequency-based Fenwick Tree
    FenwickTree(int m, const vi &s) {
        vll f(m + 1, 0);

        for (int i = 0; i < (int)s.size(); ++i) {
            ++f[s[i]];
        }

        build(f);
    }

    // Prefix Sum Query: [1, j]
    ll rsq(int j) {
        ll sum = 0;

        for (; j; j -= LSOne(j)) {
            sum += ft[j];
        }

        return sum;
    }

    // Range Sum Query: [i, j]
    ll rsq(int i, int j) {
        return rsq(j) - rsq(i - 1);
    }

    // Point Update: Add v to index i
    void update(int i, ll v) {
        for (; i < (int)ft.size(); i += LSOne(i)) {
            ft[i] += v;
        }
    }

    // Find smallest index whose prefix sum >= k
    // Binary Search: O(log^2 n)
    int select(ll k) {
        int lo = 1, hi = ft.size() - 1;

        for (int i = 0; i < 30; ++i) {
            int mid = (lo + hi) / 2;

            (rsq(1, mid) < k) ? lo = mid : hi = mid;
        }

        return hi;
    }
};

// =====================================================
// Range Update Point Query (RUPQ)
// =====================================================

class RUPQ {
private:
    FenwickTree ft;

public:
    RUPQ(int m) : ft(FenwickTree(m)) {}

    // Add v to every index in [ui, uj]
    void range_update(int ui, int uj, int v) {
        ft.update(ui, v);
        ft.update(uj + 1, -v);
    }

    // Get value at index i
    ll point_query(int i) {
        return ft.rsq(i);
    }
};

// =====================================================
// Range Update Range Query (RURQ)
// =====================================================

class RURQ {
private:
    RUPQ rupq;
    FenwickTree purq;

public:
    RURQ(int m)
        : rupq(RUPQ(m)), purq(FenwickTree(m)) {}

    // Add v to every index in [ui, uj]
    void range_update(int ui, int uj, int v) {
        rupq.range_update(ui, uj, v);

        purq.update(ui, v * (ui - 1));
        purq.update(uj + 1, -v * uj);
    }

    // Prefix Sum Query: [1, j]
    ll rsq(int j) {
        return rupq.point_query(j) * j - purq.rsq(j);
    }

    // Range Sum Query: [i, j]
    ll rsq(int i, int j) {
        return rsq(j) - rsq(i - 1);
    }
};

// =====================================================
// Main Function
// =====================================================

int main() {
    vll f = {0, 0, 1, 0, 1, 2, 3, 2, 1, 1, 0};

    FenwickTree ft(f);

    cout << ft.rsq(1, 6) << "\n";   // 7
    cout << ft.select(7) << "\n";   // 6

    ft.update(5, 1);

    cout << ft.rsq(1, 10) << "\n";  // 12

    cout << "=====\n";

    RUPQ rupq(10);
    RURQ rurq(10);

    rupq.range_update(2, 9, 7);
    rurq.range_update(2, 9, 7);

    rupq.range_update(6, 7, 3);
    rurq.range_update(6, 7, 3);

    // Display point values using RUPQ
    for (int i = 1; i <= 10; i++) {
        cout << i << " -> " << rupq.point_query(i) << "\n";
    }

    // Range Sum Queries using RURQ
    cout << "RSQ(1, 10) = " << rurq.rsq(1, 10) << "\n";
    cout << "RSQ(6, 7) = " << rurq.rsq(6, 7) << "\n";

    return 0;
}
