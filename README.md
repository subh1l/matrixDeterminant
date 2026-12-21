# Kalkulator Determinan dan Invers Matriks

Nama: Subhil Mubarak  
NPM: 140810250032  
Kelas: C

## Deskripsi
Program CLI untuk menghitung determinan matriks berordo 1x1 sampai 3x3, memeriksa apakah matriks invertible, dan menghitung inversnya.

## Latar Belakang
Determinan menentukan apakah suatu matriks persegi memiliki invers.

## Cara Menjalankan
Diperlukan compiler C++.

```bash
g++ main.cpp -o matriks
./matriks        
```

## Cara Menggunakan
1. Pilih `1` untuk mulai atau `0` untuk keluar.
2. Masukkan ordo matriks (1 sampai 3).
3. Masukkan elemen matriks baris per baris.
4. Program menampilkan matriks, metode, determinan, status invertible, dan inversnya.

Contoh input matriks 3x3:

```
1 2 3
0 1 4
5 6 0
```

Determinan: `1.00` (invertible)

Invers:

```
-24.00  18.00   5.00
20.00   -15.00  -4.00
-5.00   4.00    1.00
```

## Arsitektur Program

| Bagian | Fungsi |
|---|---|
| `struct Matrix` | Menyimpan ordo dan elemen matriks |
| `input`, `resetInput` | Membaca dan memeriksa input |
| `ordo1`, `ordo2`, `sarrus` | Menghitung determinan |
| `inverse` | Memeriksa invertibilitas dan menghitung invers |
| `printMatrix`, `printResult` | Menampilkan hasil |
| `menu` | Mengatur alur program |

Alur: input > determinan > cek invertible > invers

## Penerapan Konsep Aljabar Linier

### Determinan
- Ordo 1: det(A) = a11
- Ordo 2: det(A) = ad − bc
- Ordo 3 (Sarrus): det(A) = (aei + bfg + cdh) − (ceg + bdi + afh)

### Invers
Matriks invertible jika det(A) != 0, dengan rumus:

A^(-1) = adj(A) / det(A)

Adjoin adalah transpose dari matriks kofaktor. Transpose dilakukan dengan menyimpan hasil pada posisi `[j][i]`.

## Keterbatasan
- Ordo maksimum adalah 3.
- Nilai disimpan sebagai `float`, sehingga bisa ada error pembulatan.
- Determinan dengan nilai di bawah 0.001 dianggap 0.