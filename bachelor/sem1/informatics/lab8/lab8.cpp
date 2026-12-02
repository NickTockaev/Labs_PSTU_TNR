#include <iostream>
#include <cstdio>
using namespace std;



struct Kino
{
    char name[50];
    char director[50];
    char country[50];
    int value;
};
//------------------------------------------------
Kino inputFilm() {
    Kino film; 

    cout << "Введите название фильма: ";
    cin.getline(film.name, 50); 

    cout << "Введите режиссера: ";
    cin.getline(film.director, 50);

    cout << "Введите страну: ";
    cin.getline(film.country, 50);

    cout << "Введите приносимую прибыль: ";
    cin >> film.value;

    cin.ignore(1000, '\n');
    return film;
}

//---------------------------------------------------
void CreateFIle(const char* filename)
{
    FILE* file;
    if ((file = fopen(filename, "wb")) == NULL)
    {
        cout<<"Ошибка чтения файла\n";
        return;
    }
    int n=0;
    bool f = false;
    while(n<5 && !f)
    {
        cout<<"Введите количество фильмов (не менее 5): ";
        cin>>n;
        cin.ignore(1000, '\n');
        if (n<5)
        {
            cout<<"Нужно ввести минимум 5 элементов"<<endl;
        }
        if(n>=5)
        f = true;

    }   

    for (int i = 0; i < n; i++) {
        cout << "\n--- Ввод фильма #" << i + 1 << " ---" << endl;
        Kino film = inputFilm();

        if (fwrite(&film, sizeof(Kino), 1, file) != 1) {
            cout << "Ошибка записи в файл!" << endl;
            break;
        }
    }

    fclose(file);
    cout << "Файл успешно сформирован!\n" << endl;
}
//---------------------------------------------------
void PrintFile(const char* filename){
    FILE* file;
    if ((file = fopen(filename, "rb")) == NULL)
    {
        cout<<"Ошибка чтения файла\n";
        return;
    }

    Kino film;
    int k=1;
    cout<<"=== Содержимое файла ==="<<endl;
    while (fread(&film, sizeof(Kino), 1, file) == 1) {
        cout <<k++ << ". \"" << film.name << "\" | Режиссер: " << film.director<< " | Страна: " << film.country << " | Прибыль: " << film.value << endl;
    }

    if(ferror(file)){
        cout<<"Фалй пуст"<<endl;
    }
    fclose(file);
}
//---------------------------------------------------
int SearchFile(const char* filename, const char* targetName, int* foundIndex){
    FILE* file;
    if ((file = fopen(filename, "rb")) == NULL)
    {
        cout<<"Ошибка чтения файла\n";
        return -1;
    }
    if (foundIndex != nullptr) {
        *foundIndex = -1;
    }

    Kino temp;
    int k=0;
        while (fread(&temp, sizeof(Kino), 1, file) == 1) {
        if (targetName != nullptr && foundIndex != nullptr && *foundIndex == -1) {
            if (strcmp(temp.name, targetName) == 0) {
                *foundIndex = k;
            }
        }
        k++;
    }

    fclose(file);
    return k;
}
//---------------------------------------------------
void DeleteEl(const char* filename){
    int total = SearchFile(filename, nullptr, nullptr);
    if (total == -1) {
        cout << "Ошибка открытия файла при поиске!" << endl;
        return;
    }
    if (total < 2) {
        cout << "В файле меньше 2 элементов, удаление невозможно!" << endl;
        return;
    }

    FILE* file;
    FILE* tempFile;
    if(((file=fopen(filename, "rb"))==nullptr || (tempFile=fopen("temp.dat", "wb"))==nullptr)){
        if (file != nullptr) 
        fclose(file);
        cout << "Ошибка открытия файлов для удаления!" << endl;
        return;
    }

    Kino film;
    int limit = total-2;
    for (int i = 0; i < limit; i++) {
        if (fread(&film, sizeof(Kino), 1, file) != 1) {
            cout << "Ошибка чтения при удалении!" << endl;
            break;
        }
        if (fwrite(&film, sizeof(Kino), 1, tempFile) != 1) {
            cout << "Ошибка записи во временный файл!" << endl;
            break;
        }
    }

    fclose(file);
    fclose(tempFile);

    if(remove(filename)!=0 || rename("temp.dat", filename)!=0){
        cout << "Ошибка при замене файла!" << endl;
    } 
    else {
        cout << "Последние 2 элемента успешно удалены!\n" << endl;
    }
}
//---------------------------------------------------
void Insert(const char* filename){
    char searchName[50];

    cout << "Введите название фильма, ПОСЛЕ которого нужно добавить новый: ";
    cin.getline(searchName, 50);

    int targetIndex = -1;
    int total = SearchFile(filename, searchName, &targetIndex);

    if (total == -1) {
        cout << "Ошибка открытия файла при поиске!" << endl;
        return;
    }
    if (targetIndex == -1) {
        cout << "Фильм с названием \"" << searchName << "\" не найден!" << endl;
        return;
    }

    cout << "\nВведите данные нового фильма для вставки:" << endl;
    Kino newfilm = inputFilm();
    FILE* file;
    FILE* tempFile;
    if(((file=fopen(filename, "rb"))==nullptr || (tempFile=fopen("temp.dat", "wb"))==nullptr)){
        if (file != nullptr) 
        fclose(file);
        cout << "Ошибка открытия файлов для удаления!" << endl;
        return;
    }

    Kino currentFilm;
    int curIndex = 0;
    while((fread(&currentFilm, sizeof(Kino), 1, file)) == 1){
        if((fwrite(&currentFilm, sizeof(Kino), 1, tempFile)) != 1){
            cout << "Ошибка записи во временный файл!" << endl;
            break;
        }
        if(curIndex == targetIndex){
            if((fwrite(&newfilm, sizeof(Kino), 1, tempFile)) != 1){
                cout << "Ошибка записи во временный файл!" << endl;
                    break;
                }
        }
        curIndex++;
    }

    fclose(file);
    fclose(tempFile);

    if (remove(filename) != 0 || rename("temp.dat", filename) != 0) {
        cout << "Ошибка при замене файла!" << endl;
    } else {
        cout << "Новый элемент успешно добавлен после \"" << searchName << "\"!\n" << endl;
    }
    
}



//---------------------------------------------------

//---------------------------------------------------
int main(){
    const char* filename  = "f.dat";

    CreateFIle(filename);
    PrintFile(filename);
    DeleteEl(filename);
    Insert(filename);
    PrintFile(filename);
    return 0;
}