#include <iostream>
#include <iomanip>

struct Matrix{
    int ordo;
    float data[3][3];
};

float ordo1(Matrix matriks);
float ordo2(Matrix matriks);
float sarrus(Matrix matriks);
void input(Matrix &matriks);
void printResult(int ordo, float hasil, std::string metode);
void printMatrix(Matrix matriks);
void menu(Matrix mat);

int main(){
    Matrix matriks;
    menu(matriks);
}

void input(Matrix &matriks){
    do{
        std::cout << "Ordo matriks: "; std::cin >> matriks.ordo;
        if(matriks.ordo < 1 || matriks.ordo > 3){
            std::cout << "ordo matriks harus dalam range 1-3\n";
        }
    }while(matriks.ordo <= 1 || matriks.ordo > 3);
    std::cout << "Isi larik:\n";
    for(int i =  0; i < matriks.ordo; i++){
        for(int j = 0; j < matriks.ordo; j++){
            std::cin >> matriks.data[i][j];
        }
    }
}

void printResult(int ordo, float hasil, std::string metode){
    std::cout << "determinan dari matriks di atas menggunakan " << metode << ": " << std::fixed << std::setprecision(2) << hasil << "\n";
}

void printMatrix(Matrix matriks){
    std::cout << "\nMatriks:\n";
    for(int i = 0; i < matriks.ordo; i++){
        for(int j = 0; j < matriks.ordo; j++){
            std::cout << matriks.data[i][j] << "\t";
        }
        std::cout << "\n";
    }
}

float ordo1(Matrix matriks){
    return matriks.data[0][0];
}

float ordo2(Matrix matriks){
    return matriks.data[0][0]*matriks.data[1][1] - matriks.data[0][1]*matriks.data[1][0];
}

float sarrus(Matrix matriks){
    float result = 0;
    for(int i = 0; i < matriks.ordo; i++){
        result += matriks.data[0][i%3]*matriks.data[1][(i+1)%3]*matriks.data[2][(i+2)%3];
    }
    for(int i = matriks.ordo-1; i >= 0; i--){
        result -= matriks.data[0][i%3]*matriks.data[1][(i+2)%3]*matriks.data[2][(i+1)%3];
    }
    return result;
}

void menu(Matrix mat){
    float hasil;
    int option;
    std::string metode;
    do{
        std::cout << "\n===3x3 matrix determinant calculator===\n";
        std::cout << "1. start\n";
        std::cout << "0. exit\n";
        std::cout << "\noption: "; std::cin >> option;
        switch (option){
        case 1:
            input(mat);
            if(mat.ordo == 1){
                hasil = ordo1(mat);
                metode = "determinan 1x1";
            }else if(mat.ordo == 2){
                hasil = ordo2(mat);
                metode = "rumus ad - bc";
            }else{
                hasil = sarrus(mat);
                metode = "sarrus";
            }
            printMatrix(mat);
            printResult(mat.ordo, hasil, metode);
            break;
        
        case 0:
            std::cout << "program selesai\n";
            break;
        
        default:
            break;
        }
    }while(option != 0);
}