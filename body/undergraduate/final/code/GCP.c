// Data structure of fan
typedef struct Fan_of_u {
    int u;
    int k;
    int F[MAX_NODE_NUM];
} Fan;
// Data structure of cd_u path
typedef struct Path_cd_u {
    int c;
    int d;
    int len;
    int nodes[MAX_NODE_NUM];
} Path;

int graph[MAX_NODE_NUM][MAX_NODE_NUM];
int node_num = MAX_NODE_NUM;
int node_is_in_fan[MAX_NODE_NUM];
int node_is_in_cdu[MAX_NODE_NUM];
int color_num;
Fan fan;
Path cd_u;
int w_index;

// Color the edges of graph by Misra-Gries-GCP
void color_graph() {
    int u = 0;
    int v = 0;
    for (int i = 0; i < node_num; i++) {
        for (int j = i + 1; j < node_num; j++) {
            if (graph[i][j] == 0) {
                u = i;
                v = j;
                find_fan(u, v);
                find_color_cd();
                find_cdu();
                invert_cdu();
                w_index = find_w_index_in_fan();
                rotate_fan_w();
            }
        }
    }
}

// Judge whether color c is free (not used) on node u
int color_is_free_on_node(int c, int u) {
    for (int i = 0; i < node_num; i++) {
        if (graph[u][i] == c) {
            return 0;
        }
    }
    return 1;
}

// Initialize fan with 0
void init_fan() {
    fan.u = 0;
    fan.k = 0;
    init_1d_array(fan.F, node_num);
}

// Find a maximal fan of node u, where F[0] is node v
void find_fan(int u, int v) {
    init_1d_array(node_is_in_fan, node_num);
    init_fan();
    fan.u = u;
    fan.F[0] = v;
    fan.k = 1;
    node_is_in_fan[v] = 1;
    int flag = 0;
    while (flag == 0) {
        flag = 1;
        for (int i = 0; i < node_num; i++) {
            if ((i != u) && (node_is_in_fan[i] == 0) && (graph[i][u] > 0)) {
                if (color_is_free_on_node(graph[i][u], fan.F[fan.k - 1]) == 1) {
                    fan.F[fan.k] = i;
                    fan.k++;
                    node_is_in_fan[i] = 1;
                    flag = 0;
                }
            }
        }
    }
}

// Initialize cd_u path with 0
void init_cdu() {
    cd_u.len = 0;
    cd_u.c = 0;
    cd_u.d = 0;
    init_1d_array(cd_u.nodes, node_num);
}

// Find a maximal fan of node u, where F[0] is node v
void find_color_cd() {
    init_cdu();
    int Fk = fan.F[fan.k - 1];
    for (int i = 1; i <= node_num; i++) {
        if (color_is_free_on_node(i, fan.u) == 1) {
            cd_u.c = i;
            break;
        }
    }
    for (int i = 1; i <= node_num; i++) {
        if (color_is_free_on_node(i, Fk) == 1) {
            cd_u.d = i;
            break;
        }
    }
}

// Find the cd_u path with color c and d, node u
void find_cdu() {
    init_1d_array(node_is_in_cdu, node_num);
    cd_u.nodes[0] = fan.u;
    int flag = 0;
    while (flag == 0) {
        flag = 1;
        for (int i = 0; i < node_num; i++) {
            int color = graph[i][cd_u.nodes[cd_u.len]];
            if ((node_is_in_cdu[i] == 0) && (color > 0)) {
                if ((cd_u.len % 2 == 0) && (color == cd_u.d)) {
                    cd_u.len++;
                    cd_u.nodes[cd_u.len] = i;
                    node_is_in_cdu[i] = 1;
                    flag = 0;
                }
                else if ((cd_u.len % 2 == 1) && (color == cd_u.c)) {
                    cd_u.len++;
                    cd_u.nodes[cd_u.len] = i;
                    node_is_in_cdu[i] = 1;
                    flag = 0;
                }
            }
        }
    }
}

// Invert current cd_u path
void invert_cdu() {
    for (int i = 0; i < cd_u.len; i++) {
        if (graph[cd_u.nodes[i]][cd_u.nodes[i + 1]] == cd_u.c) {
            graph[cd_u.nodes[i]][cd_u.nodes[i + 1]] = cd_u.d;
            graph[cd_u.nodes[i + 1]][cd_u.nodes[i]] = cd_u.d;
        }
        else {
            graph[cd_u.nodes[i]][cd_u.nodes[i + 1]] = cd_u.c;
            graph[cd_u.nodes[i + 1]][cd_u.nodes[i]] = cd_u.c;
        }
    }
}

// Find node w in current fan
int find_w_index_in_fan() {
    for (int i = 0; i < fan.k; i++) {
        if (color_is_free_on_node(cd_u.d, fan.F[i]) == 1) {
            return i;
        }
    }
}

// Rotate current fan, from F[0] to node w
void rotate_fan_w() {
    if (w_index >= 0) {
        for (int i = 0; i < w_index; i++) {
            graph[fan.u][fan.F[i]] = graph[fan.u][fan.F[i + 1]];
            graph[fan.F[i]][fan.u] = graph[fan.u][fan.F[i + 1]];
        }
        graph[fan.u][fan.F[w_index]] = cd_u.d;
        graph[fan.F[w_index]][fan.u] = cd_u.d;
        if (cd_u.d > color_num) {
            color_num = cd_u.d;
        }
    }
}