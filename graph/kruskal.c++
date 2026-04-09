#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Cấu trúc biểu diễn một Cạnh
struct Edge {
    int u, v, weight;
    // Nạp chồng toán tử < để hàm sort() biết cách sắp xếp theo trọng số tăng dần
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Cấu trúc Disjoint Set (Union-Find)
struct DisjointSet {
    vector<int> parent, rank;

    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        // Ban đầu mỗi đỉnh là một tập hợp riêng biệt (cha của nó là chính nó)
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // Hàm tìm "đỉnh gốc" của một tập hợp (có tối ưu Path Compression)
    int find(int i) {
        if (parent[i] == i) return i;
        // Gán thẳng cha của đỉnh hiện tại bằng đỉnh gốc để lần sau tìm nhanh hơn
        return parent[i] = find(parent[i]);
    }

    // Hàm gộp hai tập hợp lại với nhau
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        if (root_i != root_j) {
            // Gộp gốc có bậc thấp vào gốc có bậc cao để giữ cây cân bằng
            if (rank[root_i] < rank[root_j]) {
                parent[root_i] = root_j;
            } else if (rank[root_i] > rank[root_j]) {
                parent[root_j] = root_i;
            } else {
                parent[root_j] = root_i;
                rank[root_i]++;
            }
            return true; // Gộp thành công
        }
        return false; // Hai đỉnh đã chung một tập hợp (nếu nối sẽ tạo chu trình)
    }
};

void Kruskal(int V, vector<Edge>& edges) {
    // Bước 1: Sắp xếp tất cả các cạnh theo trọng số tăng dần
    sort(edges.begin(), edges.end());

    DisjointSet ds(V);
    int mst_weight = 0;
    cout << "Kruskal - Các cạnh được chọn vào MST:" << endl;

    // Bước 2: Duyệt qua các cạnh đã sắp xếp
    for (Edge e : edges) {
        // Nếu nối đỉnh u và v không tạo thành chu trình
        if (ds.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v << " (Chi phí: " << e.weight << ")" << endl;
            mst_weight += e.weight;
        }
    }
    cout << "Tổng chi phí MST (Kruskal): " << mst_weight << "\n\n";
}