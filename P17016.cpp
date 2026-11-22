#include <cstdint>
#include <cstdio>
#include <vector>
#include <numeric>
#include <queue>
#include <cmath>

#define __pass_if(x) if(x) continue

const int32_t maxn = 505;

struct node_t {
	int32_t x, y;
} nodes[maxn];

struct edge_t{
	int32_t from, to;
	double len;
};

bool operator <(edge_t one, edge_t another) {
	return one.len < another.len;
}
bool operator >(edge_t one, edge_t another) {
	return one.len > another.len;
}

class dsu_t {
	std::vector<int32_t> index;
public:
	explicit dsu_t(int32_t capacity) :
		index(capacity) 
	{ 
		std::iota(index.begin(), index.end(), 0); 
	}

	int32_t find(int32_t x) 
	{
		return index[x] == x? x: index[x] = find(index[x]);
	}

	int32_t unite(int32_t one, int32_t another) 
	{
		index[find(one)] = index[find(another)];
	}

	bool is_united(int32_t one, int32_t another)
	{
		return find(one) == find(another);
	}
};

int32_t n, l, cx, cy;
double ans;

int main() {
	scanf("%d%d", &n, &l);

	for(int32_t i = 0; i < n; ++ i) {
		scanf("%d%d", &cx, &cy);
		nodes[i] = {cx, cy};
	}

	dsu_t dsu(n + 5);
	std::priority_queue<edge_t , std::vector<edge_t>, std::greater<edge_t>> edges;

	for(int32_t i = 0; i < n; ++ i) {
		for(int32_t j = i + 1; j < n; ++ j) {
			double len = sqrt((nodes[i].x - nodes[j].x) * (nodes[i].x - nodes[j].x) + (nodes[i].y - nodes[j].y) * (nodes[i].y - nodes[j].y));
			__pass_if(len > l);

			edges.push({i, j, len});
			// printf("build successfully: (%d, %d) -> (%d, %d) in %lf\n", nodes[i].x, nodes[i].y, nodes[j].x, nodes[j].y, len);
		}
	}

	while(!edges.empty()){
		auto current = edges.top();
		edges.pop();
		__pass_if(dsu.is_united(current.from, current.to));

		dsu.unite(current.from, current.to);
		ans += current.len;
		// printf("joined successfully: (%d, %d) -> (%d, %d) in %lf\n", nodes[current.from].x, nodes[current.from].y, nodes[current.to].x, nodes[current.to].y, current.len);
	}

	for(int32_t i = 0; i < n - 1; ++ i) {
		if(!dsu.is_united(i, i + 1)) {
			puts("Impossible");
			return 0;
		}
	}

	printf("%.2lf", ans);

	return 0;
}