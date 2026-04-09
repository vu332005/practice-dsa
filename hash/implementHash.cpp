#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

// Cấu trúc để lưu trữ cặp Key-Value
struct HashNode
{
    string key;
    int value;

    // Constructor
    HashNode(string k, int v) : key(k), value(v) {}
};

class HashTable
{
private:
    int numBuckets; // Kích thước của mảng (số lượng Bucket)

    // Mảng các danh sách liên kết để chứa dữ liệu (Separate Chaining)
    vector<list<HashNode>> table;

    // Hàm băm (Hash Function) đơn giản: chuyển chuỗi thành một index
    int hashFunction(string key)
    {
        int hashValue = 0;
        for (char c : key)
        {
            hashValue += c; // Cộng mã ASCII của từng ký tự
        }
        return hashValue % numBuckets; // Chia lấy dư để đảm bảo index nằm trong mảng
    }

public:
    // Khởi tạo Hash Table với số lượng Bucket nhất định
    HashTable(int size)
    {
        numBuckets = size;
        table.resize(size);
    }

    // 1. Thêm hoặc Cập nhật dữ liệu (Insert / Update)
    void insert(string key, int value)
    {
        int index = hashFunction(key); // Tìm vị trí Bucket

        // Duyệt qua Danh sách liên kết tại Bucket đó để xem Key đã tồn tại chưa
        for (auto &node : table[index])
        {
            if (node.key == key)
            {
                node.value = value; // Nếu đã có, cập nhật Value mới
                return;
            }
        }

        // Nếu chưa có, thêm một Node mới vào cuối Danh sách liên kết
        table[index].push_back(HashNode(key, value));
    }

    // 2. Tìm kiếm dữ liệu (Search)
    // Trả về pointer tới value nếu tìm thấy, trả về nullptr nếu không thấy
    int *search(string key)
    {
        int index = hashFunction(key);

        // Duyệt qua Danh sách liên kết tại Bucket để tìm Key -> đây là đang chỉ duyệt trong 1 list của thằng đó th (duyệt để xử lý trg hợp có đụng độ - 1 ngăn có 2 thg cùng index)
        for (auto &node : table[index])
        {
            if (node.key == key)
            {
                return &node.value; // Tìm thấy, trả về con trỏ trỏ tới giá trị
            }
        }

        return nullptr; // Không tìm thấy
    }

    // 3. Xóa dữ liệu (Remove)
    void remove(string key)
    {
        int index = hashFunction(key);

        // Dùng iterator để duyệt qua Danh sách liên kết và xóa phần tử
        auto it = table[index].begin();
        while (it != table[index].end())
        {
            if (it->key == key)
            {
                table[index].erase(it); // Xóa Node khỏi danh sách
                cout << "Da xoa key: " << key << endl;
                return;
            }
            it++;
        }
        cout << "Khong tim thay key: " << key << " de xoa." << endl;
    }

    // In toàn bộ Bảng băm ra màn hình để dễ hình dung
    void displayHash()
    {
        for (int i = 0; i < numBuckets; i++)
        {
            cout << "Bucket " << i << ": ";
            for (auto &node : table[i])
            {
                cout << "[" << node.key << ": " << node.value << "] -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

int main()
{
    // Tạo một Bảng băm với 5 Buckets
    HashTable ht(5);

    // Thêm dữ liệu
    ht.insert("John", 25);
    ht.insert("Jane", 22);
    ht.insert("Bob", 30);
    ht.insert("Alice", 28);
    ht.insert("Tom", 35); // Có khả năng gây đụng độ vì số lượng Bucket nhỏ

    cout << "--- TRANG THAI BANG BAM BAN DAU ---" << endl;
    ht.displayHash();

    // Tìm kiếm
    cout << "\n--- TIM KIEM ---" << endl;
    string searchKey = "Bob";
    int *result = ht.search(searchKey);
    if (result != nullptr)
    {
        cout << "Tim thay " << searchKey << ", tuoi: " << *result << endl;
    }
    else
    {
        cout << "Khong tim thay " << searchKey << endl;
    }

    // Xóa
    cout << "\n--- XOA DU LIEU ---" << endl;
    ht.remove("Jane");

    cout << "\n--- TRANG THAI BANG BAM SAU KHI XOA ---" << endl;
    ht.displayHash();

    return 0;
}