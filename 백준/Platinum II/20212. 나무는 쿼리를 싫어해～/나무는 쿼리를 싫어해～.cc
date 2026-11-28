#include <bits/stdc++.h>

typedef long long ll;
typedef unsigned long long ull;
using namespace std;

#define fastio ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define endl "\n"

struct query1 {
	int left, right, k;
};

struct query2 {
	int left, right, k, iidx, idx;
};

bool operator<(query2 a, query2 b) {
	if (a.k != b.k) {
		return a.k < b.k;
	}
	return a.iidx < b.iidx;
}

int n, q;
ll seg[801270], ans[101270];
ll lazy[801270];
vector<query1> query1s;
vector<query2> query2s;
set<int> tmp;
vector<int> nums;
void lazy_update(int node, int s, int e) {
    if (lazy[node]) {
        seg[node] += (ll)(nums[e+1] - nums[s]) * lazy[node];
        if (s != e) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
}
ll query(int node, int s, int e, int l, int r) {
    lazy_update(node, s, e);
    if (r < s || e < l) return 0;
    if (l <= s && e <= r) return seg[node];
    int mid = (s + e) / 2;
    return query(node * 2, s, mid, l, r) + query(node * 2 + 1, mid + 1, e, l, r);
}
ll update(int node, int s, int e, int l, int r, int val) {
    lazy_update(node, s, e);
    if (r < s || e < l) return seg[node];
    if (l <= s && e <= r) {
        lazy[node] += val;
        lazy_update(node, s, e);
        return seg[node];
    }
    int mid = (s + e) / 2;
    return seg[node] = update(node * 2, s, mid, l, r, val) + update(node * 2 + 1, mid + 1, e, l, r, val);
}

int main() {
	fastio;
    cin >> n;
	int cnt = 0;
	for (int i = 0; i < n; ++i) {
		int q, a, b, c;
		cin >> q >> a >> b >> c;
		if (q == 1) {
			query1s.push_back({a,b,c});
		}
		else {
			query2s.push_back({a,b,c,i,cnt++});
		}
		tmp.insert(a); tmp.insert(a+1);
		tmp.insert(b); tmp.insert(b+1);
	}
	while (!tmp.empty()) {
		nums.push_back(*tmp.begin());
		tmp.erase(tmp.begin());
	}
	stable_sort(nums.begin(), nums.end());
	stable_sort(query2s.begin(), query2s.end());

	int m = nums.size();
	int cur_idx = 0;
	for (int i = 0; i < query1s.size(); ++i) {
		int a = query1s[i].left, b = query1s[i].right, k = query1s[i].k;
		int idxa = lower_bound(nums.begin(),nums.end(),a)-nums.begin(), idxb = lower_bound(nums.begin(),nums.end(),b)-nums.begin();
		update(1, 0, m-1, idxa, idxb, k);
		while (cur_idx < query2s.size() && query2s[cur_idx].k-1 == i) {
			int idx = query2s[cur_idx].idx, x = query2s[cur_idx].left, y = query2s[cur_idx].right;
			int idxx = lower_bound(nums.begin(),nums.end(),x)-nums.begin(), idxy = lower_bound(nums.begin(),nums.end(),y)-nums.begin();
			ans[idx] = query(1, 0, m-1, idxx, idxy);
			cur_idx++;
		}
	}
	for (int i = 0; i < query2s.size(); ++i) {
		cout << ans[i] << endl;
	}
	return 0;
}