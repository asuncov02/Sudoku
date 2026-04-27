#include <iostream>
#include <iomanip>
#include <random>

using namespace std;

void PatternGen(int (&pattern)[3][3], random_device &rd, mt19937 &gen, uniform_int_distribution<> &distrib, int k);
void PrintPattern(int pattern);
void UsePattern(int (&pattern)[3][3], int (&sudoku)[9][9], int rowNum, int collumnNum);
void RollPattern(int (&pattern)[3][3]);

void PrintSudoku(int (&sudoku)[9][9]);
void ShuffleRow(int (&sudoku)[9][9], int rowA, int rowB);
void ShuffleCollum(int (&sudoku)[9][9], int colA, int colB);
void CenterPatternGen(int (&pattern)[3][3], int k);



int main(int argc, char **argv) {

    // Обработка входного параметра
    int input {};
    if (argc == 1) 
    {
        cout << "Лёгкий" << endl;
    }
    else if (argc == 2)
    {
        input = atoi(argv[1]);
        switch (input)
        {
        case 0:
            cout << "Лёгкий" << endl;
            break;
        case 1 :
            cout << "Средний" << endl;
            break;
        case 2 :
            cout << "Сложный" << endl;
            break;
        default:
            cout << "Неправильный ввод";
            break;
        }
    }
    else 
    {
        cout << "Неправильный ввод";
        abort();
    }

    // Запуск генератора
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib3(0, 2);
    uniform_int_distribution<> distrib9(0, 8);


    // Уровни сложности
    int easy[9][3] = {  //[i][0] - угол, [i][1] - ребро, [i][2] - центр
        {4, 6, 1},
        {6, 4, 1},
        {5, 5, 1},
        {6, 3, 5},
        {3, 6, 5},
        {4, 5, 5},
        {4, 4, 9},
        {3, 5, 9},
        {5, 3, 9}
    };

    int medium[9][3] = {
        {4, 8, 1},
        {8, 4, 1},
        {5, 7, 1},
        {4, 7, 4},
        {5, 6, 5},
        {6, 5, 5},
        {6, 4, 8},
        {6, 4, 9},
        {5, 5, 9}
    };

    int hard[9][3] = {
        {6, 6, 5},
        {6, 5, 9},
        {5, 6, 9},
        {6, 6, 4},
        {6, 5, 8},
        {5, 7, 8},
        {7, 5, 5},
        {5, 7, 5},
        {5, 7, 4},
    };

    // Базовый правильный массив Судоку
    int initialSudoku[9][9] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9},
        {4, 5, 6, 7, 8, 9, 1, 2, 3},
        {7, 8, 9, 1, 2, 3, 4, 5, 6},
        {2, 3, 4, 5, 6, 7, 8, 9, 1},
        {5, 6, 7, 8, 9, 1, 2, 3, 4},
        {8, 9, 1, 2, 3, 4, 5, 6, 7},
        {3, 4, 5, 6, 7, 8, 9, 1, 2},
        {6, 7, 8, 9, 1, 2, 3, 4, 5},
        {9, 1, 2, 3, 4, 5, 6, 7, 8}
    };
    
    // Базовые паттерны
    int cornerPattern[3][3] = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };

    int edgePattern[3][3] = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };

    int centerPattern[3][3] = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };

    int newSudoku[9][9] {};
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            newSudoku[i][j] = initialSudoku[i][j];
        }
    }

    for (int i = 0; i < 3; i += 3) // Перестановка строк
    {
        uint8_t r1 = distrib3(gen);
        uint8_t r2 = distrib3(gen);

        if (r1 == r2)

        {
            r2 = (r1 + 1) % 3;
        }
        ShuffleRow(newSudoku, i + r1, i + r2);
    }

    for(int i = 0; i < 9; i += 3)   // Перестановка столбцов
    {
        uint8_t r3 = distrib3(gen);
        uint8_t r4 = distrib3(gen);

        if (r3 == r4)
        {
            r4 = (r3 + 1) % 3;
        }
        ShuffleCollum(newSudoku, i + r3, i + r4);
    }


    // Уровень сложности
    int level {};
    int k = distrib9(gen); // Выбор случайного набора

    // Генерация паттернов
    switch (input)
    {
    case 0:
        PatternGen(cornerPattern, rd, gen, distrib3, easy[k][0]);
        PatternGen(edgePattern, rd, gen, distrib3, easy[k][1]);
        CenterPatternGen(centerPattern, easy[k][2]);
        break;
    case 1:
        PatternGen(cornerPattern, rd, gen, distrib3, medium[k][0]);
        PatternGen(edgePattern, rd, gen, distrib3, medium[k][1]);
        CenterPatternGen(centerPattern, medium[k][2]);
        break;
    case 2:
        PatternGen(cornerPattern, rd, gen, distrib3, hard[k][0]);
        PatternGen(edgePattern, rd, gen, distrib3, hard[k][1]);
        CenterPatternGen(centerPattern, hard[k][2]);
        break;
    }


    for(int i = 0; i < 9; i += 3)
    {
        for(int j = 0; j < 9; j += 3)
        {
            if(j == 3 && i == 3)
            {
                UsePattern(centerPattern, newSudoku, i, j);
            }
            else if((j == 0 && i == 0) || 
                    (j == 0 && i == 6) ||
                    (j == 6 && i == 0) ||
                    (j == 6 && i == 6))
            {
                UsePattern(cornerPattern, newSudoku, i, j);
                RollPattern(cornerPattern);
            }
            else
            {
                UsePattern(edgePattern, newSudoku, i, j);
                RollPattern(edgePattern);
            }
        }
    }

    PrintSudoku(newSudoku);

    return 0;
}
void PrintPattern(int pattern[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << pattern[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}
void PrintSudoku(int (&sudoku)[9][9])
{
    // Вывод массива на экран
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            {
                if (sudoku[i][j] == 0) cout << "_ ";
                else cout << sudoku[i][j] << " ";
                // Добавляем вертикальные разделители каждые 3 столбца
                if ((j + 1) % 3 == 0 && j < 8) {
                cout << "| ";
            }
            }
            
        }
        cout << "\n";
        // Добавляем горизонтальные разделители каждые 3 строки
        if ((i + 1) % 3 == 0 && i < 8) {
            cout << "------+-------+------\n";
        }
    }
    cout << "\n" << endl;
}
void ShuffleRow(int (&sudoku)[9][9], int rowA, int rowB)
{
    int tempRow[9]{};
    for (int i = 0; i < 9; i++) tempRow[i] = sudoku[rowA][i];

    for (int i = 0; i < 9; i++) sudoku[rowA][i] = sudoku[rowB][i];

    for (int i = 0; i < 9; i++) sudoku[rowB][i] = tempRow[i];
}

void ShuffleCollum(int (&sudoku)[9][9], int collA, int collB)
{
    int tempColl[9]{};
    for (int i = 0; i < 9; i++) tempColl[i] = sudoku[i][collA];

    for (int i = 0; i < 9; i++) sudoku[i][collA] = sudoku[i][collB];

    for (int i = 0; i < 9; i++) sudoku[i][collB] = tempColl[i];

}
void PatternGen(int (&pattern)[3][3], random_device &rd, mt19937 &gen, uniform_int_distribution<> &distrib, int k) // k - количество пустых клеток в квадрате 3 х 3
{
    for(int i = 0; i < k; i++)
    {
        uint8_t x = distrib(gen);
        uint8_t y = distrib(gen);
        if(pattern[x][y] == 0) 
        {
            i--;
        }
        else
        {
            pattern[x][y] = 0;
        }
    }
}
void CenterPatternGen(int (&pattern)[3][3], int k)
{
    switch(k)
    {       
        case 1:
            pattern[1][1] = 0;
            break;

        case 4:
            pattern[0][0] = 0;
            pattern[0][2] = 0;
            pattern[2][2] = 0;
            pattern[2][0] = 0;
            break; 

        case 5:
            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                {
                    if ((i + j == 2) || (i == j))
                    {
                        pattern[i][j] = 0;
                    }
                    
                }
            }
            break;

        case 8:
            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                {
                    if((i == 1) && (j == 1))
                    {
                        continue;
                    }
                    else
                    {
                        pattern[i][j] = 0;
                    } 
                }
            }
            break;

        case 9:
            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                {
                    pattern[i][j] = 0;
                }
            }
            break;
    }    
}

void UsePattern(int (&pattern)[3][3], int (&sudoku)[9][9], int rowNum, int collumnNum)
{
    for(int i = rowNum; i < rowNum + 3; i++)
    {
        for(int j = collumnNum; j < collumnNum + 3; j++)
        {
            sudoku[i][j] *= pattern[i % 3][j % 3];
        }
    }
}

void RollPattern(int (&pattern)[3][3])
{
    int temp = pattern[0][0];
    pattern[0][0] = pattern[0][2];
    pattern[0][2] = pattern[2][2];
    pattern[2][2] = pattern[2][0];
    pattern[2][0] = temp;

    temp = pattern[0][1];
    pattern[0][1] = pattern[1][2];
    pattern[1][2] = pattern[2][1];
    pattern[2][1] = pattern[1][0];
    pattern[1][0] = temp;

    
}