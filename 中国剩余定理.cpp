#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <stack>
#include <utility>
using namespace std;

typedef long long ll;

ll exgcd(ll a, ll b, ll& x, ll& y){
	if (b == 0) {  // ax + by = gcd(a, b)
		x = 1;
		y = 0;
		return a;
	}
	ll x1, y1;
	ll g = exgcd(b, a % b, x1, y1);
	x = y1;
	y = x1 - a / b * y1;
	return g;
}

ll inv(ll a, ll mod){
	ll x, y;
	ll g=exgcd(a, mod, x, y);
	if (g != 1) return -1; // No modular inverse if a and mod are not coprime
	x %= mod;
	if (x < 0) x += mod;
	return x;
}
int main() {
	int n;
	while (cin >> n) {
		if (n == 0)break;
		vector<vector<ll>> l(n, vector<ll>(6));
		int i, j;
		for (i = 0; i < n; i++) {
			for (j = 0; j < 6; j++) {
				cin >> l[i][j];
			}
		}
		int m = 0;
		while (m < n) {
			ll a = l[m][1]; ll b = l[m][3]; ll c = l[m][5];
			ll x = l[m][0]; ll y = l[m][2]; ll z = l[m][4];
			ll sum = x * y * z;
			ll m1 = sum / x; ll m2 = sum / y; ll m3 = sum / z;
			ll t1 = inv(m1, x); ll t2 = inv(m2, y); ll t3 = inv(m3, z);
			if(t1== -1 || t2 == -1 || t3 == -1) {
				cout << "ReLine" << endl;
				m++;
				continue;
			}
			ll ans = (a * m1 * t1 + b * m2 * t2 + c * m3 * t3) % sum;
			cout << ans << endl;
			m++;
		}
	}
	return 0;
}
