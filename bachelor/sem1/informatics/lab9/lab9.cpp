#include <iostream>
#include <cstdio>
using namespace std;


void CreateFile(const char* filename)
{
    FILE* file;
    if ((file = fopen(filename, "w")) == NULL)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }

    int n;
    do {
        cout << "Введите кол-во строк (не меньше 10): ";
        cin >> n;
    } while (n < 10);

    cin.ignore(); 

    char str[256];
    for (int i = 0; i < n; i++) {
        cout << "Строка " << i + 1 << ": ";
        cin.getline(str, sizeof(str));
        fputs(str, file);
        fputs("\n", file);
    }

    fclose(file);
    cout << "Файл успешно сформирован!\n\n";
}
//-------------------------------------------------------
bool Fword(const char* line)
{
    char firstWord[256];
    int firstLen = 0;
    int i = 0;

    while (line[i] == ' ') {
        i++;
    }

    while (line[i] != '\0' && line[i] != ' ' && line[i] != '\n' && line[i] != '\r') {
        firstWord[firstLen] = line[i];
        firstLen++;
        i++;
    }
    firstWord[firstLen] = '\0';

    if (firstLen == 0) {
        return false;
    }

    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r') {
        while (line[i] == ' ') {
            i++;
        }

        if (line[i] == '\0' || line[i] == '\n' || line[i] == '\r') {
            break;
        }

        int j = 0;
        bool isMatch = true;

        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\n' && line[i] != '\r') {
            if (line[i] != firstWord[j]) {
                isMatch = false;
            }
            i++;
            j++;
        }

        if (isMatch && j == firstLen) {
            return true;
        }
    }

    return false;
}
//-----------------------------------------------
void CopyValidLines(const char* sourceFile, const char* destFile)
{
    FILE* in = fopen(sourceFile, "r");
    FILE* out = fopen(destFile, "w");

    if (in == NULL || out == NULL) {
        cout << "Ошибка открытия файлов при копировании\n";
        if (in != NULL) fclose(in);
        if (out != NULL) fclose(out);
        return;
    }

    char buf[256];
    while (fgets(buf, sizeof(buf), in) != NULL) {
        if (!Fword(buf)) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
    cout << "Строки успешно отфильтрованы в " << destFile << "!\n\n";
}
//------------------------------------------------------
void CountLetters(const char* filename)
{
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        cout << "Ошибка открытия файла " << filename << "\n";
        return;
    }

    char buffer[256];
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        int count = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            char c = buffer[i];
            if (c >= 'A' && c <= 'Z') {
                c = c + ('a' - 'A');
            }
            if (c >= 'a' && c <= 'z') {
                if (c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u' && c != 'y') {
                    count++;
                }
            }
        }
        cout << "Первая строка файла " << filename << ": " << buffer;
        cout << "Количество согласных букв в ней: " << count << "\n";
    } else {
        cout << "Файл " << filename << " пуст (подходящих строк не нашлось).\n";
    }

    fclose(file);
}
//-----------------------------------------------------------

int main(){
    setlocale(LC_ALL, ".65001");
    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";


    CreateFile(file1);
    Fword(file1);
    CopyValidLines(file1, file2);
    CountLetters(file2);

    return 0;
}