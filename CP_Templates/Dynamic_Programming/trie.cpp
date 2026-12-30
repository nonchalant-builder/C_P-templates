#include <bits/stdc++.h>

using namespace std;

using ll = long long;


ostream& s(ostream &out){
    out << fixed << setprecision(6);

    return out;
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   int a ,b,c,x,y;

   cin >> a >>b >> c >> x>>y;

   cout << s << double(2*x*a+b) << "\n";

}