// O(n 2^n): f[mask] = sum of f[sub] over all sub of mask
for (int i = 0; i < n; i++)
	for (int mask = 0; mask < (1 << n); mask++)
		if (mask >> i & 1) f[mask] += f[mask ^ (1 << i)];
// undo: same loops with -=. supersets: if (!(mask >> i & 1))
