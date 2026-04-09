#include <iostream>
using namespace std;

// Hàm vun đống (Heapify) một cây con với nút gốc là i
void heapify(int arr[], int n, int i)
{
    int largest = i;       // Khởi tạo largest là gốc
    int left = 2 * i + 1;  // Vị trí nút con trái
    int right = 2 * i + 2; // Vị trí nút con phải

    // Nếu nút con trái lớn hơn gốc
    if (left < n && arr[left] > arr[largest])
    {
        largest = left;
    }

    // Nếu nút con phải lớn hơn largest hiện tại
    if (right < n && arr[right] > arr[largest])
    {
        largest = right;
    }

    // Nếu largest không phải là gốc (tức là có nút con lớn hơn cha)
    if (largest != i)
    {
        swap(arr[i], arr[largest]); // Đổi chỗ cha và con

        // Sau khi đổi chỗ, cây con bên dưới có thể bị hỏng quy tắc.
        // Tiếp tục gọi đệ quy để vun đống cây con đó.
        heapify(arr, n, largest);
    }
}

// Hàm Heap Sort chính
void heapSort(int arr[], int n)
{
    // Bước 1: Xây dựng Max-Heap từ mảng ban đầu
    // Bắt đầu từ nút cha cuối cùng (n/2 - 1) lùi về gốc (0)
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    // Bước 2: Lần lượt trích xuất phần tử lớn nhất ra khỏi Heap
    for (int i = n - 1; i > 0; i--)
    {
        // Di chuyển phần tử lớn nhất (đang ở đỉnh) về cuối mảng
        swap(arr[0], arr[i]);

        // Gọi lại heapify cho gốc để tìm phần tử lớn nhất tiếp theo
        // Lưu ý: Kích thước của heap bây giờ là i (đã loại bỏ các phần tử cuối đã sắp xếp)
        heapify(arr, i, 0);
    }
}

// Hàm in mảng
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

int main()
{
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Mang ban dau:\n";
    printArray(arr, n);

    heapSort(arr, n);

    cout << "\nMang sau khi sap xep (Heap Sort):\n";
    printArray(arr, n);

    return 0;
}