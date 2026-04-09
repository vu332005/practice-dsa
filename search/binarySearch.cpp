#include <iostream>
using namespace std;

int binarySearch(int a[], int n, int x)
{
    int left = 0;
    int right = n - 1;
    while (left <= right)
    {
        // Tìm vị trí chính giữa (Viết cách này để tránh tràn bộ nhớ nếu left và right quá lớn)
        int mid = left + (right - left) / 2;

        if (a[mid] == x)
        {
            return mid;
        }

        if (a[mid] < x)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
    return -1;
}

int main()
{
    // LƯU Ý QUAN TRỌNG: Mảng BẮT BUỘC PHẢI ĐƯỢC SẮP XẾP TĂNG DẦN
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Mang hien tai: ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << "\n\n";

    // --- Trường hợp 1: Tìm một số CÓ trong mảng ---
    int x = 23;
    int result1 = binarySearch(arr, n, x);

    if (result1 == -1)
    {
        cout << "-> Khong tim thay so " << x << " trong mang.\n";
    }
    else
    {
        cout << "-> Tim thay so " << x << " tai vi tri index: " << result1 << "\n";
    }

    // --- Trường hợp 2: Tìm một số KHÔNG CÓ trong mảng ---
    int y = 100;
    int result2 = binarySearch(arr, n, y);

    if (result2 == -1)
    {
        cout << "-> Khong tim thay so " << y << " trong mang.\n";
    }
    else
    {
        cout << "-> Tim thay so " << y << " tai vi tri index: " << result2 << "\n";
    }

    return 0;
}