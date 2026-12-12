#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct ElmPelanggan *adrPelanggan;
typedef struct ElmPesanan *adrPesanan;

struct Pelanggan{
    string idPelanggan;
    string nama;
    string noHP;
};

struct Pesanan{
    string idPesanan;
    string jenisLayanan;
    string paketKecepatan;
    float berat;
    int biaya;
    string tanggalMasuk;
    string tanggalSelesai;
    string status;

};

struct ElmPesanan{
    Pesanan info;
    adrPesanan next;
};

struct ElmPelanggan{
    Pelanggan info;
    adrPelanggan next;
    adrPelanggan prev;
    adrPesanan lastChild;
    adrPesanan firstChild;
};

struct ListPelanggan{
    adrPelanggan first;
    adrPelanggan last;
};

void createList(ListPelanggan &L);
bool isEmpty(ListPelanggan L);
adrPelanggan createParent(string id, string nama, string noHP);
void insertParent(ListPelanggan &L, adrPelanggan p);
void deleteParent(ListPelanggan &L, string id);
adrPelanggan findParent(ListPelanggan L, string id);
void printParent(ListPelanggan L);

adrPesanan createChild(string id, string jenis, string layanan, string masuk, string selesai, float berat);
void insertChild(adrPelanggan p, adrPesanan q);
void deleteChild(adrPelanggan p, string idPesanan);
void printChild(adrPelanggan p);
adrPesanan findChild(ListPelanggan L, string idPesanan);
void printAll(ListPelanggan L);
int hitungBiaya(float berat, string layanan, string paket);
void rekapBiaya(ListPelanggan L);
bool updateStatus(ListPelanggan &L);
void laporanPesanan(ListPelanggan L);
void insertDataPelanggan(ListPelanggan &L);
string inputAngka(string pesan);
string inputHuruf(string pesan);
void sortPesanan(adrPelanggan p, int urutan);
void sortPelanggan(ListPelanggan &L);

#endif // TUBES_H_INCLUDED
