#include <iostream>
using namespace std;

// Hàm đổi chỗ 2 phần tử
void swap(int &a, int &b)
{
    int t = a;
    a = b;
    b = t;
}

// Hàm Phân hoạch (Partition)
int partition(int arr[], int low, int high)
{
    int pivot = arr[high]; // Chọn phần tử cuối cùng làm chốt
    int i = (low - 1);     // i là chỉ số của phần tử nhỏ hơn chốt (ranh giới)

    for (int j = low; j <= high - 1; j++)
    {
        // Nếu phần tử hiện tại nhỏ hơn chốt
        if (arr[j] < pivot)
        {
            i++;                  // Mở rộng ranh giới của nhóm nhỏ hơn chốt
            swap(arr[i], arr[j]); // Đưa phần tử nhỏ hơn về bên trái
        }
    }
    // Đưa chốt vào vị trí chính xác (nằm giữa nhóm nhỏ hơn và lớn hơn)
    swap(arr[i + 1], arr[high]);

    // Trả về vị trí chính xác của chốt
    return (i + 1);
}

// Hàm Quick Sort đệ quy
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        // pi là "Partition Index" - vị trí chốt đã nằm đúng chỗ
        int pi = partition(arr, low, high);

        // Gọi đệ quy sắp xếp mảng con bên trái chốt
        quickSort(arr, low, pi - 1);

        // Gọi đệ quy sắp xếp mảng con bên phải chốt
        quickSort(arr, pi + 1, high);
    }
}

// Hàm in mảng ra màn hình
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main()
{
    int arr[] = {10, 80, 30, 90, 40, 50, 70};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Mang ban dau: \n";
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    cout << "Mang sau khi sap xep (Quick Sort): \n";
    printArray(arr, n);

    return 0;
}