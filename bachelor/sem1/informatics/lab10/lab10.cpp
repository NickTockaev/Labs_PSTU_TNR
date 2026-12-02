#include <iostream>
#include <cstring>
using namespace std;


char** FormMatr(int n, int MaxLen){
    char** matr = new char*[n];
    cout<<"Введите строки: "<<endl;
    cin.ignore();
    for(int i=0; i<n; i++)
    {
        matr[i] = new char[MaxLen+1];
        cin.getline(matr[i], MaxLen + 1);
    }
    return matr;
}
//-------------------------------------------
void PrintMatr(char** arr, int n){
    for (int i = 0; i < n; i++) {
        cout << i << ": " << arr[i] << endl;
    }

}
//-------------------------------------------
void TransformMatr(char** arr, int* n){
    for(int i=0; i<*n; i++)
    {
        int len = strlen(arr[i]);
        if(len>0 && (arr[i][0] == 'a' && arr[i][len-1] == 'a')){
            delete[] arr[i];
            for(int j=i; j<*n-1;j++){
                arr[j] = arr[j+1];
            }
            (*n)--;
            i--;
        }
    }
    
}
//-------------------------------------------
void DeleteMatr(char** matr, int* n){
    for(int i=0; i<*n; i++)
    {
        delete[] matr[i];
    }
    delete[] matr;
}
//-------------------------------------------
//-------------------------------------------

int main(){
    int n, MaxLen;
    cout<<"Введите количество строк: "<<endl;
    cin>>n;
    cout<<"Введите максимальный размер строки: "<<endl;
    cin>>MaxLen;

    char** arr = FormMatr(n, MaxLen);

    cout << "\nИсходный массив:" << endl;
    PrintMatr(arr, n);

    TransformMatr(arr, &n);

    cout << "\nМассив после удаления строк на 'a':" << endl;
    PrintMatr(arr, n);

    DeleteMatr(arr, &n);

    return 0;


}