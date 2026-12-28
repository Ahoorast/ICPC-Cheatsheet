template< class Int >
void factor( Int n, vector< Int > &p ) { // sorted, O(sqrt(n))
	for( Int i = 2; i * i <= n; i++ )
		while( n % i == 0 ) p.push_back( i ), n /= i;
	if( n > 1 ) p.push_back( n );
}

/* Returns the number of positive integers that are
 * relatively prime to n. As efficient as factor().
 **/
int phi( int n ) {
	vector< int > p;
	factor( n, p );
	for( int i = 0; i < ( int )p.size(); i++ ) {
		if( i && p[i] == p[i - 1] ) continue;
		n /= p[i];
		n *= p[i] - 1;
	}
	return n;
}