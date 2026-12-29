DILWORTH THEOREM
Let S be a finite partially ordered set. The size of a maximal antichain equals the size of a minimal chain cover of S. This is called the Dilworth’s theorem.

The width of a finite partially ordered set S is the maximum size of an antichain in S. In other words, the width of a finite partially ordered set S is the minimum number of chains needed to cover S, i.e. the minimum number of chains such that any element of S is in at least one of the chains.

Definition of chain : A chain in a partially ordered set is a subset of elements which are all comparable to each other.
Definition of antichain : An antichain is a subset of elements, no two of which are comparable to each other.

GALLAI THEOREM
a(G) := max{|C| | C is a stable set},
b(G) := min{|W| | W is a vertex cover},
c(G) := max{|M| | M is a matching},
d(G) := min{|F| | F is an edge cover}.
Gallai’s theorem: If G = (V, E) is a graph without isolated vertices, then
a(G) + b(G) = |V| = c(G) + d(G).

KONIG THEOREM
König theorem can be proven in a way that provides additional useful information beyond just its truth: the proof provides a way of constructing a minimum vertex cover from a maximum matching. Let {G=(V,E)} be a bipartite graph, and let the vertex set { V}  be partitioned into left set { L} and right set { R}. Suppose that { M} is a maximum matching for { G}. No vertex in a vertex cover can cover more than one edge of { M} (because the edge half-overlap would prevent { M} from being a matching in the first place), so if a vertex cover with { |M|} vertices can be constructed, it must be a minimum cover.
To construct such a cover, let { U} be the set of unmatched vertices in { L} (possibly empty), and let { Z} be the set of vertices that are either in { U} or are connected to { U} by alternating paths (paths that alternate between edges that are in the matching and edges that are not in the matching). Let
{ K=(L - Z) Union (R Intersect Z).}
Every edge { e} in { E} either belongs to an alternating path (and has a right endpoint in { K}), or it has a left endpoint in { K}. For, if { e} is matched but not in an alternating path, then its left endpoint cannot be in an alternating path (for such a path could only end at { e}) and thus belongs to { L- Z}. Alternatively, if { e} is unmatched but not in an alternating path, then its left endpoint cannot be in an alternating path, for such a path could be extended by adding { e} to it. Thus, { K} forms a vertex cover.
Additionally, every vertex in { K} is an endpoint of a matched edge. For, every vertex in { L - Z} is matched because Z is a superset of U, the set of unmatched left vertices. And every vertex in { R intersect Z} must also be matched, for if there existed an alternating path to an unmatched vertex then changing the matching by removing the matched edges from this path and adding the unmatched edges in their place would increase the size of the matching. However, no matched edge can have both of its endpoints in { K}. Thus, { K} is a vertex cover of cardinality equal to { M}, and must be a minimum vertex cover.
