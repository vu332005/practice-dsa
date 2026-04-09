#include <iostream>
using namespace std;

// Hàm gộp 2 mảng con: arr[left...mid] và arr[mid+1...right]
void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1; // Số lượng phần tử của mảng con thứ nhất
    int n2 = right - mid;    // Số lượng phần tử của mảng con thứ hai

    // Tạo các mảng tạm thời
    int *L = new int[n1];
    int *R = new int[n2];

    // Copy dữ liệu vào mảng tạm L[] và R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Gộp 2 mảng tạm thời vào lại mảng chính arr[]
    int i = 0;    // Con trỏ (chỉ số) ban đầu của mảng con thứ nhất
    int j = 0;    // Con trỏ (chỉ số) ban đầu của mảng con thứ hai
    int k = left; // Con trỏ (chỉ số) ban đầu của mảng được gộp

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy các phần tử còn lại của mảng L (nếu có)
    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy các phần tử còn lại của mảng R (nếu có)
    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    // Giải phóng bộ nhớ mảng tạm
    delete[] L;
    delete[] R;
}

// Hàm chia nhỏ mảng và gọi hàm gộp
void mergeSort(int arr[], int left, int right)
{
    if (left >= right)
    {
        return; // Điểm dừng của đệ quy: mảng có độ dài <= 1
    }

    int mid = left + (right - left) / 2; // Tìm điểm chính giữa để chia đôi (tránh tràn bộ nhớ so với (left+right)/2)

    // Gọi đệ quy nửa đầu và nửa sau
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    // Gộp hai nửa đã sắp xếp lại với nhau
    merge(arr, left, mid, right);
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
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Mang ban dau: \n";
    printArray(arr, n);

    mergeSort(arr, 0, n - 1);

    cout << "Mang sau khi sap xep (Merge Sort): \n";
    printArray(arr, n);

    return 0;
}