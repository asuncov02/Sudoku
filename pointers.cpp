#include <iostream>
using namespace std;

int main()
{   
    int arr[9][9] {};
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            arr[i][j] = i + j;
        }
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            {
                if (arr[i][j] < 10)
                {
                    cout << " " << arr[i][j] << " ";
                }
                else
                {
                    cout << arr[i][j] << " ";
                }
                
                // Добавляем вертикальные разделители каждые 3 столбца
                // if ((j + 1) % 3 == 0 && j < 8) {
                // cout << "| ";
            // }
            }
            
        }
        cout << "\n";
        // // Добавляем горизонтальные разделители каждые 3 строки
        // if ((i + 1) % 3 == 0 && i < 8) {
        //     cout << "------+-------+------\n";
        // }
    }
    cout << "\n" << endl;

}