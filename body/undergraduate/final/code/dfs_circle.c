#define MAX_NODE_NUM    32

int topo_nbr[MAX_NODE_NUM][MAX_NODE_NUM];
int visit[MAX_NODE_NUM];
int directed_route[MAX_NODE_NUM];
int max_directed_route[MAX_NODE_NUM];
int src_node;
int route_length;
int max_route_lenth;

// DFS find max circle of graph matrix: topo_nbr[MAX_NODE_NUM][MAX_NODE_NUM]
void rte_dfs(void) {
{
    for (src_node = 0; src_node < MAX_NODE_NUM; src_node++) {
        rte_dfs_circle(-1, src_node);
    }
}

// DFS find max-unvisited-path from node last to cur
void rte_dfs_circle(int last, int cur) {
    int i, j;

    visit[cur] = 1;
    directed_route[route_length] = cur;
    route_length++;
    for (i = 0; i < MAX_NODE_NUM; i++) {
        if ((topo_nbr[cur][i] == 1) && (i == src_node) && (last != src_node)) {
            directed_route[route_length] = i;
            if (max_route_lenth < route_length) {
                max_route_lenth = route_length;
                for (j = 0; j < route_length; j++) {
                    max_directed_route[j] = directed_route[j];
                }
            }
        }
        if ((visit[i] == 0) && (topo_nbr[cur][i] == 1)) {
            rte_dfs_circle(cur, i);
        }
    }
    route_length--;
    visit[cur] = 0;
}