#include<bits/stdc++.h>
using namespace std;
/* This is a block comment
   spanning multiple lines
   that should be fully stripped */
int32_t main()
{
    // read n
    int n;
    cin >> n; // read the value
    /* compute the sum */
    int sum = 0;
    for (int i = 0; i < n; i++) { // loop
        sum += i; // accumulate
    }
    cout << sum << endl; // print result
    return 0;
}
