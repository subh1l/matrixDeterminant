#include <iostream>
#include <iomanip>
#include <string>

struct Matrix{
    int ordo;
    float data[3][3];
};

float ordo1(Matrix matriks);
float ordo2(Matrix matriks);
float sarrus(Matrix matriks);
void resetInput();
void input(Matrix &matriks);
void printResult(float hasil, std::string metode);
void printMatrix(Matrix matriks);
void inverse(Matrix matriks, float det);
void menu(Matrix mat);

int main(){
    Matrix matriks;
    menu(matriks);
}

void resetInput(){
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    std::cout << "input harus berupa angka: ";
}

void input(Matrix &matriks){
    do{
        std::cout << "Ordo matriks: ";
        while(!(std::cin >> matriks.ordo)){
            resetInput();
        }
        if(matriks.ordo < 1 || matriks.ordo > 3){
            std::cout << "ordo matriks harus dalam range 1-3\n";
        }
    }while(matriks.ordo < 1 || matriks.ordo > 3);
    std::cout << "Isi larik:\n";
    for(int i = 0; i < matriks.ordo; i++){
        for(int j = 0; j < matriks.ordo; j++){
            while(!(std::cin >> matriks.data[i][j])){
                resetInput();
            }
        }
    }
}

void printResult(float hasil, std::string metode){
    std::cout << "\nMetode: " << metode << "\n";
    std::cout << "Determinan: " << std::fixed << std::setprecision(2) << hasil << "\n";
}

void printMatrix(Matrix matriks){
    for(int i = 0; i < matriks.ordo; i++){
        for(int j = 0; j < matriks.ordo; j++){
            std::cout << std::fixed << std::setprecision(2) << matriks.data[i][j] << "\t";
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
    for(int i = 0; i < 3; i++){
        result += matriks.data[0][i]*matriks.data[1][(i+1)%3]*matriks.data[2][(i+2)%3];
        result -= matriks.data[0][i]*matriks.data[1][(i+2)%3]*matriks.data[2][(i+1)%3];
    }
    return result;
}

void inverse(Matrix matriks, float det){
    if(det > -0.001 && det < 0.001){
        std::cout << "Matriks tidak invertible\n";
        return;
    }

    Matrix hasil;
    hasil.ordo = matriks.ordo;

    if(matriks.ordo == 1){
        hasil.data[0][0] = 1 / det;
    }else if(matriks.ordo == 2){
        hasil.data[0][0] = matriks.data[1][1] / det;
        hasil.data[0][1] = -matriks.data[0][1] / det + 0.0f;
        hasil.data[1][0] = -matriks.data[1][0] / det + 0.0f;
        hasil.data[1][1] = matriks.data[0][0] / det;
    }else{
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                float kofaktor = matriks.data[(i+1)%3][(j+1)%3]*matriks.data[(i+2)%3][(j+2)%3]
                               - matriks.data[(i+1)%3][(j+2)%3]*matriks.data[(i+2)%3][(j+1)%3];
                hasil.data[j][i] = kofaktor / det + 0.0f;
            }
        }
    }

    std::cout << "Matriks invertible\n";
    std::cout << "\nInvers:\n";
    printMatrix(hasil);
}

void menu(Matrix mat){
    float det;
    int option;
    std::string metode;
    do{
        std::cout << "\n===Kalkulator Determinan dan Invers===\n";
        std::cout << "1. start\n";
        std::cout << "0. exit\n";
        std::cout << "\noption: ";
        while(!(std::cin >> option)){
            resetInput();
        }

        switch(option){
        case 1:
            input(mat);
            if(mat.ordo == 1){
                det = ordo1(mat);
                metode = "determinan 1x1";
            }else if(mat.ordo == 2){
                det = ordo2(mat);
                metode = "rumus ad - bc";
            }else{
                det = sarrus(mat);
                metode = "sarrus";
            }
            std::cout << "\nMatriks:\n";
            printMatrix(mat);
            printResult(det, metode);
            inverse(mat, det);
            break;
        case 0:
            std::cout << "program selesai\n";
            break;
        default:
            std::cout << "pilihan tidak tersedia\n";
            break;
        }
    }while(option != 0);
}