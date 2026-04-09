#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// ==========================================
// 1. THUẬT TOÁN BFS (Dùng Queue - Hàng đợi)
// ==========================================
void BFS(int startNode, const vector<vector<int>>& adj, vector<bool>& visited) {
    queue<int> q;

    // Bước 1: Đưa đỉnh xuất phát vào queue và đánh dấu đã thăm
    q.push(startNode);
    visited[startNode] = true;

    cout << "Thứ tự duyệt BFS: ";

    // Bước 2: Lặp khi queue vẫn còn phần tử
    while (!q.empty()) {
        // Lấy đỉnh ở đầu hàng đợi ra để xử lý
        int curr = q.front();
        q.pop();
        cout << curr << " "; // In ra đỉnh đang xét

        // Xét tất cả các hàng xóm (đỉnh kề) của đỉnh hiện tại
        for (int neighbor : adj[curr]) {
            // Nếu hàng xóm này chưa từng được thăm
            if (!visited[neighbor]) {
                visited[neighbor] = true; // Đánh dấu đã thăm ngay lập tức
                q.push(neighbor);         // Xếp hàng xóm vào cuối hàng đợi
            }
        }
    }
    cout << endl;
}

// ==========================================
// 2. THUẬT TOÁN DFS (Dùng Đệ quy - Thay thế cho Stack)
// ==========================================
void DFS(int curr, const vector<vector<int>>& adj, vector<bool>& visited) {
    // Bước 1: Đánh dấu đỉnh hiện tại là đã thăm và xử lý (in ra)
    visited[curr] = true;
    cout << curr << " ";

    // Bước 2: "Đào sâu" - Xét các hàng xóm của đỉnh hiện tại
    for (int neighbor : adj[curr]) {
        // Nếu thấy một hàng xóm chưa thăm, nhảy sang thăm nó ngay lập tức
        if (!visited[neighbor]) {
            DFS(neighbor, adj, visited); 
        }
    }
}

int main() {
    // Giả sử đồ thị có 6 đỉnh, đánh số từ 0 đến 5
    int V = 6; 
    
    // vector chứa các vector con để lưu danh sách kề
    vector<vector<int>> adj(V);

    // Xây dựng đồ thị vô hướng (thêm cạnh)
    // 0 --- 1 --- 3
    // |     |     |
    // 2 --- 4 --- 5
    adj[0] = {1, 2};
    adj[1] = {0, 3, 4};
    adj[2] = {0, 4};
    adj[3] = {1, 5};
    adj[4] = {1, 2, 5};
    adj[5] = {3, 4};

    // Khởi tạo mảng đánh dấu (ban đầu chưa thăm đỉnh nào)
    vector<bool> visitedBFS(V, false);
    vector<bool> visitedDFS(V, false);

    // Gọi hàm chạy thử với đỉnh bắt đầu là 0
    BFS(0, adj, visitedBFS);

    cout << "Thứ tự duyệt DFS: ";
    DFS(0, adj, visitedDFS);
    cout << endl;

    return 0;
}