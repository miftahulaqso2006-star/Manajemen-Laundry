#include <iostream>
#include "Tubes.h"

using namespace std;

void createList(ListPelanggan &L){
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmpty(ListPelanggan L){
    return L.first == nullptr;
}

adrPelanggan createParent(string id, string nama, string noHP){
    adrPelanggan p = new ElmPelanggan;

    p->info.idPelanggan = id;
    p->info.nama = nama;
    p->info.noHP = noHP;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstChild = nullptr;
    p->lastChild = nullptr;

    return p;
}

void insertParent(ListPelanggan &L, adrPelanggan p){
    if (isEmpty(L)){
        L.first = p;
        L.last = p;
    }else{
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

void deleteParent(ListPelanggan &L, string id){
    adrPelanggan p = findParent(L, id);

    if (p == nullptr){
        cout << "Pelanggan tidak ditemukan" << endl;
    }else{
        adrPesanan q = p->firstChild;

        while (q != nullptr){
            adrPesanan deleteP = q;
            q = q->next;
            delete deleteP;
        }
        if (p == L.first && p == L.last){
            L.first = nullptr;
            L.last = nullptr;
        }else if (p == L.first){
            L.first = p->next;
            L.first->prev = nullptr;
        }else if (p == L.last){
            L.last = p->prev;
            L.last->next = nullptr;
        }else{
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }

        delete p;
        cout << "Data pelanggan berhasil dihapus" << endl;
    }
}

adrPelanggan findParent(ListPelanggan L, string id){
    adrPelanggan p = L.first;

    while (p != nullptr){
        if (p->info.idPelanggan == id){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printParent(ListPelanggan L){
    adrPelanggan p = L.first;

    if (isEmpty(L)){
        cout << "Data pelanggan masih kosong" << endl;
    }else{
        while (p != nullptr){
            cout << "ID Pelanggan :" << p->info.idPelanggan << endl;
            cout << "Nama         :" << p->info.nama << endl;
            cout << "No HP        :" << p->info.noHP << endl;
            cout << "-------------------------" << endl;

            p = p->next;
        }
    }
}

adrPesanan createChild(string id, string paket, string layanan, string masuk, string selesai, float berat){
    adrPesanan q = new ElmPesanan;

    q->info.idPesanan = id;
    q->info.jenisLayanan = layanan;
    q->info.paketKecepatan = paket;
    q->info.berat = berat;
    q->info.tanggalMasuk = masuk;
    q->info.tanggalSelesai = selesai;
    q->info.biaya = hitungBiaya(berat, layanan, paket);
    q->info.status = "Menunggu";
    q->next = nullptr;

    return q;
}

void insertChild(adrPelanggan p, adrPesanan q){
    if (p->firstChild == nullptr){
        p->firstChild = q;
        p->lastChild = q;
    }else{
        p->lastChild->next = q;
        p->lastChild = q;
    }
}

void deleteChild(adrPelanggan p, string id){
    adrPesanan q = p->firstChild;
    adrPesanan prev = nullptr;
    bool ketemu = false;

    while (q != nullptr && !ketemu){
        if (q->info.idPesanan == id){
            ketemu = true;

            if (prev == nullptr){
                p->firstChild = q->next;
            }else{
                prev->next = q->next;
            }

            if (q == p->lastChild){
                p->lastChild = prev;
            }

            delete q;
            cout << "Pesanan berhasil dihapus!" << endl;
        }else{
            prev = q;
            q = q->next;
        }
    }

    if (!ketemu){
        cout << "Pesanan tidak ditemukan!" << endl;
    }
}

void printChild(adrPelanggan p){
    if (p->firstChild == nullptr){
        cout  << "Pelanggan belum memiliki pesanan" << endl;
    }else{
        adrPesanan q = p->firstChild;

        while (q != nullptr){
            cout << "ID Pesanan        :" << q->info.idPesanan << endl;
            cout << "Jenis Layanan     :" << q->info.jenisLayanan << endl;
            cout << "Paket Kecepatan   :" << q->info.paketKecepatan << endl;
            cout << "Berat             :" << q->info.berat << " kg" << endl;
            cout << "Tanggal Masuk     :" << q->info.tanggalMasuk << endl;
            cout << "Tanggal Selesai   :" << q->info.tanggalSelesai << endl;
            cout << "Total Biaya       : Rp" << q->info.biaya << endl;
            cout << "Status            :" << q->info.status << endl;
            cout << "-------------------------" << endl;

            q = q->next;
        }
    }
}

adrPesanan findChild(ListPelanggan L, string id){
    adrPelanggan p = L.first;

    while (p != nullptr){
        adrPesanan q = p->firstChild;

        while (q != nullptr){
            if (q->info.idPesanan == id){
                return q;
            }
            q = q->next;
        }
        p = p->next;
    }
    return nullptr;
}

void printAll(ListPelanggan L){
    adrPelanggan p = L.first;

    if (isEmpty(L)){
        cout << "Belum ada data pelanggan" << endl;
    }else{
        while (p != nullptr){
        cout << "================================" << endl;
        cout << "DATA PELANGGAN" << endl;
        cout << "================================" << endl;
        cout << "ID Pelanggan : " << p->info.idPelanggan << endl;
        cout << "Nama         : " << p->info.nama << endl;
        cout << "No HP        : " << p->info.noHP << endl;

        cout << "\nDATA PESANAN" << endl;
        printChild(p);

        p = p->next;

        }
    }
}

int hitungBiaya(float berat, string layanan, string paket){
    int tarif = 0;

    if (layanan == "Cuci"){
        if (paket == "Reguler"){
            tarif = 4000;
        }else if (paket == "Express"){
            tarif = 7000;
        }
    }else if (layanan == "Setrika"){
        if (paket == "Reguler"){
            tarif = 3500;
        }else if (paket == "Express"){
            tarif = 6000;
        }
    }else if (layanan == "Cuci+Setrika"){
        if (paket == "Reguler"){
            tarif = 6500;
        }else if (paket == "Express"){
            tarif = 10000;
        }
    }
    return berat * tarif;
}

void rekapBiaya(ListPelanggan L){
    adrPelanggan p = L.first;
    int totalSemua = 0;
    int totalPelanggan;

    if (p == nullptr){
        cout << "Tidak ada data" << endl;
    }else{
        while (p != nullptr){
            adrPesanan q = p->firstChild;
            totalPelanggan = 0;

            while (q != nullptr){
                totalPelanggan = totalPelanggan + q->info.biaya;
                q = q->next;
            }

            cout << "Nama Pelanggan : " << p->info.nama << endl;
            cout << "Total Biaya    : Rp" << totalPelanggan << endl;

            totalSemua = totalSemua + totalPelanggan;
            p = p->next;
        }

        cout << "================================" << endl;
        cout << "TOTAL SELURUH LAUNDRY: Rp" << totalSemua << endl;
        cout << "================================" << endl;
    }
}

bool updateStatus(ListPelanggan &L){
    string id;
    string pilihan;

    id = inputAngka("Masukkan ID pesanan: ");
    adrPesanan q = findChild(L, id);

    if (q == nullptr){
        cout << "Pesanan tidak ditemukan!" << endl;
        return false;
    } else {
        cout << "Status saat ini: " << q->info.status << endl;

        cout << "\nPilih Status Baru:" << endl;
        cout << "1. Menunggu" << endl;
        cout << "2. Diproses" << endl;
        cout << "3. Selesai" << endl;
        pilihan = inputAngka("Pilihan: ");

        if (pilihan == "1"){
            q->info.status = "Menunggu";
            cout << "Status berhasil diubah!" << endl;
        }else if (pilihan == "2"){
            q->info.status = "Diproses";
            cout << "Status berhasil diubah!" << endl;
        }else if (pilihan == "3"){
            q->info.status = "Selesai";
            cout << "Status berhasil diubah!" << endl;
        }else{
            cout << "Pilihan tidak valid!" << endl;
            return false;
        }
    }
    return true;
}

void laporanPesanan(ListPelanggan L){
    adrPelanggan p = L.first;
    adrPesanan q;

    int totalPesanan = 0;
    int pesananSelesai = 0;

    while (p != nullptr){
        q = p->firstChild;

        while (q != nullptr){
            totalPesanan = totalPesanan + 1;

            if (q->info.status == "Selesai"){
                pesananSelesai = pesananSelesai + 1;
            }

            q = q->next;
        }

        p = p->next;
    }

    cout << "\n===== LAPORAN PESANAN LAUNDRY =====" << endl;
    cout << "Jumlah Seluruh Pesanan : " << totalPesanan << endl;
    cout << "Jumlah Pesanan Selesai : " << pesananSelesai << endl;
}

void insertDataPelanggan(ListPelanggan &L){
    adrPelanggan p;
    adrPesanan q;

    p = createParent("0001", "IlhamA", "08123456789");
    insertParent(L, p);
    q = createChild("001", "Reguler", "Cuci",  "01-12-2026", "03-12-2026", 3);
    insertChild(p,q);
    q = createChild("002", "Reguler", "Cuci+Setrika", "01-12-2026", "03-12-2026", 2);
    insertChild(p,q);

    p = createParent("0002", "Dimas", "08219494303");
    insertParent(L, p);
    q = createChild("003", "Reguler", "Cuci+Setrika", "01-12-2026", "03-12-2026", 4);
    insertChild(p,q);

    p = createParent("0003", "Siti", "08112429298");
    insertParent(L, p);
    q = createChild("004", "Express", "Cuci+Setrika", "02-12-2026", "03-12-2026", 3);
    insertChild(p,q);

    p = createParent("0004", "Budi", "08123840284");
    insertParent(L, p);
    q = createChild("005", "Reguler", "Cuci+Setrika", "02-12-2026", "04-12-2026", 2);
    insertChild(p,q);
    q = createChild("006", "Express", "Setrika", "02-12-2026", "03-12-2026", 1);
    insertChild(p,q);

    p = createParent("0005", "Yanti", "08139485028");
    insertParent(L, p);
    q = createChild("007", "Express", "Cuci", "05-12-2026", "06-12-2026", 3);
    insertChild(p,q);
    q = createChild("008", "Express", "Setrika", "09-12-2026", "10-12-2026", 1);
    insertChild(p,q);
}

string inputAngka(string pesan){
    string s;
    bool valid = false;
    int i;
    
    while (!valid){
        cout << pesan;
        cin >> s;

        valid = true;
        i = 0;
        while (s[i] != '\0'){
            if (s[i] < '0' || s[i] > '9'){
                valid = false;
            }
            i = i + 1;
        }
        if (!valid){
            cout << "Input harus berupa angka! Silahkan input ulang." << endl;
        }
    }
    return s;
}

string inputHuruf(string pesan){
    string s;
    bool valid = false;
    int i;
    
    while (!valid){
        cout << pesan;
        cin >> s;

        valid = true;
        i = 0;
        while (s[i] != '\0'){
            if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))){
                valid = false;
            }
            i = i + 1;
        }
        if (!valid){
            cout << "Input harus berupa huruf! Silahkan input ulang." << endl;
        }
    }
    return s;
}

void sortPesanan(adrPelanggan p, int urutan){
    adrPesanan a;
    adrPesanan b;
    pesanan temp;
    bool tukar;

    a = p->firstChild;
    while (a != nullptr){
        b = a->next;
        while (b != nullptr){
            tukar = false;
            
            if (urutan == 1 && a->info.biaya > b->info.biaya){
                tukar = true;
            }
            if (urutan == 2 && a->info.biaya < b->info.biaya){
                tukar = true;
            }
            if (tukar){
                temp = a->info;
                a->info = b->info;
                b->info = temp;
            }
            b = b->next;
        }
        a = a->next;
    }
}

void sortPelanggan(ListPelanggan &L){
    adrPelanggan a;
    adrPelanggan b;
    Pelanggan tempInfo;
    adrPesanan tempFirst;
    adrPesanan tempLast;

    a = L.first;
    while (a != nullptr){
        b = a->next;
        while (b != nullptr){
            if (a->info.nama > b->info.nama){
                tempInfo = a->info;
                a->info = b->info;
                b->info = tempInfo;

                tempFirst = a->firstChild;
                a->firstChild = b->firstChild;
                b->firstChild = tempFirst;

                tempLast = a->lastChild;
                a->lastChild = b->lastChild;
                b->lastChild = tempLast;
            }
            b = b->next;
        }
        a = a->next;
    }
}
