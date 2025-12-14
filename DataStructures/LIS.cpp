lis.push_back(a[1]);
for (int i = 2; i <= n; i++) {
    if (a[i] < lis[0])
        lis[0] = a[i];
    else if (a[i] >= lis[l])
         l++, lis.push_back(a[i]);
    else
        lis[upper_bound(lis.begin(), lis.end(), a[i]) - lis.begin()] = a[i];
}
